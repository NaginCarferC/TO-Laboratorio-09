#include "ViveroPrototipos.h"
#include <iostream>

int main() {
    ViveroPrototipos vivero;

    std::cout << "Clonando ejemplares para los 4 sectores del vivero...\n\n";

    vivero.agregarLotePorClonacion("hiedra", 2);
    Planta* bugambiliaEspecial = vivero.agregarPorClonacion("bugambilia");
    if (bugambiliaEspecial != nullptr) {
        bugambiliaEspecial->establecerAlturaCm(200.0);
        bugambiliaEspecial->establecerPrecio(55.0);
    }

    vivero.agregarPorClonacion("molle");
    Planta* pinoGrande = vivero.agregarPorClonacion("pino");
    if (pinoGrande != nullptr) {
        pinoGrande->establecerAlturaCm(250.0);
        pinoGrande->establecerPrecio(130.0);
    }

    vivero.agregarLotePorClonacion("geranio", 3);
    vivero.agregarPorClonacion("orquidea");

    vivero.agregarPorClonacion("ficus_bonsai");
    Planta* arceAntiguo = vivero.agregarPorClonacion("arce_bonsai");
    if (Bonsai* bonsai = dynamic_cast<Bonsai*>(arceAntiguo)) {
        bonsai->establecerEdadAnios(18);
        bonsai->establecerPrecio(320.0);
    }

    vivero.mostrarTodo();

    return 0;
}
