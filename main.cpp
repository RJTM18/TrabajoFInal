#include "pch.h"
#include "FrmGame.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<System::String ^> ^args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew TrabajoFInalRafael::FrmGame());
    return 0;
}
