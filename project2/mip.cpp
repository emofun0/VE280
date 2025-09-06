#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <cstring> //to use "strcmp" compare argv
#include "image.h"

using namespace std;

void readImage(std::istream &ifs, Image &imI) {
    string encoding; int m;
    ifs >> encoding >> imI.w >> imI.h >> m; //read width and height

    if (encoding == "P6" and m == 255) { //examine the format
        ifs.get(); //skip a blank char
        for (unsigned int i = 0; i < imI.h; i++){
            for (unsigned int j = 0; j < imI.w; j++) {
                ifs.read((char *) &imI.image[i][j], sizeof(Rgb)); //read pixel by pixel
            }
        }
    }
}

void writeImage(std::ostream &ofs, const Image &imI) {
    ofs << "P6" << endl << imI.w << ' ' << imI.h << endl << "255" << endl;
    for (unsigned int i = 0; i < imI.h; i++){
        for (unsigned int j = 0; j < imI.w; j++){
            ofs.write((char *) &imI.image[i][j], sizeof(Rgb));
        }
    }
}

void verticalFlip(const Image &imI, Image &imO) {
    imO.w = imI.w; imO.h = imI.h;
    for (unsigned int i = 0; i < imO.h; i++){
        for (unsigned int j = 0; j < imO.w; j++){
            imO.image[i][j] = imI.image[imO.h - 1 - i][j];
        }
    }
}

void rotate90(const Image &imI, Image &imO) {
    imO.w = imI.h; imO.h = imI.w; //switch width and height of input
    for (unsigned int i = 0; i < imO.h; i++){
        for (unsigned int j = 0; j < imO.w; j++){
            imO.image[i][j]= imI.image[imI.h - 1 - j][i];
        }
    }
}

void intensityInversion(const Image &imI, Image &imO) {
    imO.w = imI.w; imO.h = imI.h;
    for (unsigned int i = 0; i < imO.h; i++){
        for (unsigned int j = 0; j < imO.w; j++){
            imO.image[i][j].red = M - imI.image[i][j].red; //reverse all colors
            imO.image[i][j].green = M - imI.image[i][j].green;
            imO.image[i][j].blue = M - imI.image[i][j].blue;
        }
    }
}

typedef unsigned char (*Agg)(const unsigned char values[3][3]);

void filter(const Image &imI, Image &imO, Agg f) {
    imO.w = imI.w; imO.h = imI.h;
    Image imM; imM.w = imI.w + 2; imM.h = imI.h + 2;
    Rgb ZERO; ZERO.red = 0; ZERO.green = 0; ZERO.blue = 0;

    for (unsigned int i = 0; i < imM.h; i++){ //create a new image larger to avoid boundary conditions
        for (unsigned int j = 0; j < imM.w; j++){
            if (i == 0 or i == imM.h - 1 or j == 0 or j == imM.w - 1) { imM.image[i][j] = ZERO; }
            else { imM.image[i][j] = imI.image[i - 1][j - 1]; }
        }
    }

    unsigned char kernel_red[3][3], kernel_green[3][3], kernel_blue[3][3];
    for (unsigned int i = 0; i < imO.h; i++) {
        for (unsigned int j = 0; j < imO.w; j++) {
            for (int a = 0; a < 3; a++) {
                for (int b = 0; b < 3; b++) {
                    kernel_red[a][b] = imM.image[i + a][j + b].red;
                    kernel_green[a][b] = imM.image[i + a][j + b].green;
                    kernel_blue[a][b] = imM.image[i + a][j + b].blue;
                }
            }
            imO.image[i][j].red = f(kernel_red);
            imO.image[i][j].green= f(kernel_green);
            imO.image[i][j].blue = f(kernel_blue);
        }
    }
}

unsigned char max(const unsigned char values[3][3]) {
    unsigned char max = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (values[i][j] > max) { max = values[i][j]; }
        }
    }
    return max;
}

unsigned char mean(const unsigned char values[3][3]) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            sum += int(values[i][j]);
        }
    }
    double mean = sum / 9.00;
    return (unsigned char) mean;
}

unsigned char median(const unsigned char values[3][3]) {
    unsigned char list[9]; int list_ptr = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            list[list_ptr] = values[i][j];
            list_ptr++;
        }
    }
    sort(list, list + 9);
    return list[4]; //the middle one
}

void transform(const Image &imI, Image &imO, const string& name) {
    if (name == "verticalFlip") { verticalFlip(imI, imO); }
    else if (name == "rotate90") { rotate90(imI, imO); }
    else if (name == "intensityInversion") { intensityInversion(imI, imO); }
    else if (name == "maxFilter") { filter(imI, imO, max); }
    else if (name == "meanFilter") { filter(imI, imO, mean); }
    else if (name == "medianFilter") { filter(imI, imO, median); }
}



int main(int argc, char* argv[]) {
    int cnt_help = 0; int cnt_input = 0; int cnt_output = 0; int cnt_transform = 0; //count arguments
    string input_name, output_name, transform_name;
    for (int i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "--help")) { cnt_help++; }
        if (!strcmp(argv[i], "-i")) { cnt_input++; input_name = argv[i + 1]; }
        if (!strcmp(argv[i], "-o")) { cnt_output++; output_name = argv[i + 1]; }
        if (!strcmp(argv[i], "-t")) { cnt_transform++; transform_name = argv[i + 1]; }
    }

    if (cnt_help > 0) { cout << HELP_MESSAGE << endl; } else {
        if (cnt_transform == 0 or !(transform_name == "verticalFlip" or transform_name == "rotate90" or
                transform_name == "intensityInversion" or transform_name == "maxFilter" or
                transform_name == "meanFilter" or transform_name == "medianFilter")) { //check transform name
            cout << TRANSFORM_ERROR << endl;
        } else {
            Image image_original;
            if (cnt_input == 0) { readImage(cin, image_original); } //default input cin
            else {
                ifstream ifs(input_name, ios_base::in | ios_base::binary); //input from ...
                if (!ifs.good()) {
                    cout << FILE_NOT_EXIST_ERROR << endl;
                    ifs.close();
                } else {
                    if (input_name.substr(input_name.size() - 4) != ".ppm") { //check whether ppm file
                        cout << FILE_TYPE_ERROR << endl;
                        ifs.close();
                    }
                }
                if (ifs.is_open()) {
                    readImage(ifs, image_original);
                    ifs.close();
                } else { //cout << "Input file does not open." << endl;
                    return 0;
                }
            }

            Image image_transformed;
            transform(image_original, image_transformed, transform_name); //transform image

            if (cnt_output == 0) { writeImage(cout, image_transformed); } //default output cout
            else {
                ofstream ofs(output_name, ios_base::out | ios_base::binary); //output to test_out.ppm
                if (ofs.is_open()) {
                    writeImage(ofs, image_transformed);
                    ofs.close();
                } else { cout << "Output file does not open." << endl; }
            }
        }
    }

    return 0;
}
