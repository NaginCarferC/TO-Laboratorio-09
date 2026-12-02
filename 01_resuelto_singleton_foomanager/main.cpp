#include <iostream>
#include "FooManager.h"

using namespace std;

int main() {
    cout << "Patron singleton" << endl;

    FooManager::Create();

    FooManager* pMyFoo1 = FooManager::GetInst();
    if (pMyFoo1 != nullptr) {
        cout << "Primera instancia SampleData: " << pMyFoo1->GetSampleData() << endl;
        cout << "Direccion pMyFoo1: " << pMyFoo1 << endl;
    }

    FooManager* pMyFoo2 = FooManager::GetInst();
    if (pMyFoo2 != nullptr) {
        cout << "Segunda instancia SampleData: " << pMyFoo2->GetSampleData() << endl;
        cout << "Direccion pMyFoo2: " << pMyFoo2 << endl;
    }

    cout << "Misma direccion de memoria: "
         << (pMyFoo1 == pMyFoo2 ? "Si" : "No") << endl;

    return 0;
}
