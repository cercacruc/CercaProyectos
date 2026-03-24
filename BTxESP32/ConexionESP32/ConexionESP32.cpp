#include "pch.h"

using namespace System;
using namespace System::IO::Ports;

int main(array<System::String ^> ^args)
{
    SerialPort^ port = gcnew SerialPort("COM12", 115200);

    try {
        port->Open();
        Console::WriteLine("Conectado al ESP32");

        while (true) {
            Console::Write("Mensaje: ");
            String^ input = Console::ReadLine();

            port->Write(input + "\n"); // IMPORTANTE
        }
    }
    catch (Exception^ e) {
        Console::WriteLine("Error: " + e->Message);
    }

    if (port->IsOpen)
        port->Close();

    return 0;
}
