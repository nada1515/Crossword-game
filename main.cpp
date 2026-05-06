#using <mscorlib.dll> // This line is crucial and prevents the E2020 nullptr error.

#include "Header.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace CrosswordGUI;

[STAThread]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    Application::Run(gcnew MyForm());

    return 0;
}