#ifndef VIVERO_PROTOTIPOS_H
#define VIVERO_PROTOTIPOS_H

#include "Planta.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class ViveroPrototipos {
public:
    ViveroPrototipos();

    void registrarPrototipo(const std::string& clave, std::unique_ptr<Planta> prototipo);
    Planta* agregarPorClonacion(const std::string& clave);
    void agregarLotePorClonacion(const std::string& clave, int cantidad);

    void mostrarSector(SectorVivero sector) const;
    void mostrarTodo() const;

private:
    std::unordered_map<std::string, std::unique_ptr<Planta>> prototipos;
    std::unordered_map<int, std::vector<std::unique_ptr<Planta>>> sectores;
};

#endif
