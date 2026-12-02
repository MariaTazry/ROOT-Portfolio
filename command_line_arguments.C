
#include <iostream>
#include "TFile.h"
#include "TString.h"

using namespace std;

void command_line_arguments(
    int a = 5,
    int b = 10,
    TString filename = ""
)
{
    // STEP 1: Display input parameters
    cout << "First number: " << a << endl;
    cout << "Second number: " << b << endl;

    // STEP 2: Calculate product
    int product = a * b;

    cout << "Product: " << product << endl;

    // STEP 3: Read an optional ROOT file
    if (filename.Length() > 0)
    {
        cout << "Requested file: " << filename << endl;

        TFile *file = TFile::Open(filename.Data(), "READ");

        if (!file || file->IsZombie())
        {
            cout << "Error: Cannot open ROOT file!" << endl;
            if (file) delete file;
            return;
        }

        cout << "ROOT file opened successfully!" << endl;

        // Display objects stored inside the file
        file->ls();

        file->Close();
        delete file;
    }
}
