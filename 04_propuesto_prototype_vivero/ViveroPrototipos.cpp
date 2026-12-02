#include "ViveroPrototipos.h"
#include <iostream>

ViveroPrototipos::ViveroPrototipos() {
    registrarPrototipo("hiedra",
        std::make_unique<PlantaTrepadora>("Hiedra Inglesa", 120.0, 3, "Semisombra", 28.0, "Muro"));
    registrarPrototipo("bugambilia",
        std::make_unique<PlantaTrepadora>("Bugambilia", 160.0, 4, "Sol directo", 42.0, "Enrejado"));

    registrarPrototipo("molle",
        std::make_unique<ArbolNormal>("Molle Serrano", 210.0, 7, "Sol directo", 85.0, "Frondosa"));
    registrarPrototipo("pino",
        std::make_unique<ArbolNormal>("Pino Radiata", 190.0, 6, "Sol directo", 95.0, "Piramidal"));

    registrarPrototipo("geranio",
        std::make_unique<PlantaOrnamental>("Geranio", 40.0, 2, "Sol directo", 18.0, "Rojo"));
    registrarPrototipo("orquidea",
        std::make_unique<PlantaOrnamental>("Orquidea", 35.0, 5, "Luz indirecta", 65.0, "Blanco"));

    registrarPrototipo("ficus_bonsai",
        std::make_unique<Bonsai>("Ficus Retusa", 28.0, 2, "Luz indirecta", 180.0, 8, "Moyogi"));
    registrarPrototipo("arce_bonsai",
        std::make_unique<Bonsai>("Arce Japones", 24.0, 2, "Semisombra", 240.0, 12, "Chokkan"));
}

void ViveroPrototipos::registrarPrototipo(const std::string& clave, std::unique_ptr<Planta> prototipo) {
    prototipos[clave] = std::move(prototipo);
}

Planta* ViveroPrototipos::agregarPorClonacion(const std::string& clave) {
    auto it = prototipos.find(clave);
    if (it == prototipos.end()) {
        std::cout << "[Error] Prototipo no encontrado: " << clave << "\n";
        return nullptr;
    }
    auto clon = it->second->clonar();
    int claveSector = static_cast<int>(clon->obtenerSector());
    Planta* ptr = clon.get();
    sectores[claveSector].push_back(std::move(clon));
    return ptr;
}

void ViveroPrototipos::agregarLotePorClonacion(const std::string& clave, int cantidad) {
    for (int i = 0; i < cantidad; ++i) {
        agregarPorClonacion(clave);
    }
}

void ViveroPrototipos::mostrarSector(SectorVivero sector) const {
    int claveSector = static_cast<int>(sector);
    std::cout << "=== SECTOR: " << sectorATexto(sector) << " ===\n";
    auto it = sectores.find(claveSector);
    if (it == sectores.end() || it->second.empty()) {
        std::cout << "  Sin plantas registradas.\n\n";
        return;
    }
    std::cout << "  Total ejemplares: " << it->second.size() << "\n";
    for (const auto& planta : it->second) {
        planta->mostrar();
    }
    std::cout << "\n";
}

void ViveroPrototipos::mostrarTodo() const {
    mostrarSector(SectorVivero::Trepadoras);
    mostrarSector(SectorVivero::ArbolesNormales);
    mostrarSector(SectorVivero::Ornamentales);
    mostrarSector(SectorVivero::Bonsais);
}
