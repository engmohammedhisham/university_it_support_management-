#include <iostream>
#include <string>
#include "Organizer.h"
#include "UI.h"
using namespace std;
int main(int argc, char* argv[]){
    UI ui;
    bool interactive = ui.chooseMode();
    string inputFile;
    string outputFile;
    if (argc > 1){
        inputFile = argv[1];
    }
    else{
        inputFile = "sample_input.txt";
    }

    if (argc > 2){
        outputFile = argv[2];
    }
    else{
        outputFile = "output.txt";
    }

    if (!ui.readFileNames(inputFile, outputFile)){
        return 1;
    }
    Organizer organizer;
    if (!organizer.loadInputFile(inputFile)){
        cout << "Could not load input file: " << inputFile << '\n';
        return 1;
    }

    organizer.runSimpleSimulator(ui, interactive, outputFile);
    return 0;
}
