#include "Planta.h"
#include <iomanip>
#include <iostream>

std::string sectorATexto(SectorVivero sector) {
    switch (sector) {
        case SectorVivero::Trepadoras: return "Trepadoras";
        case SectorVivero::ArbolesNormales: return "Arboles Normales";
        case SectorVivero::Ornamentales: return "Ornamentales";
        case SectorVivero::Bonsais: return "Bonsais";
    }
    return "Desconocido";
}

Planta::Planta(std::string especie,
               SectorVivero sector,
               double alturaCm,
               int riegoDias,
               std::string luz,
               double precio)
    : especie(std::move(especie)),
      sector(sector),
      alturaCm(alturaCm),
      riegoDias(riegoDias),
      luz(std::move(luz)),
      precio(precio) {}

SectorVivero Planta::obtenerSector() const { return sector; }
const std::string& Planta::obtenerEspecie() const { return especie; }
void Planta::establecerAlturaCm(double nuevaAltura) { alturaCm = nuevaAltura; }
void Planta::establecerPrecio(double nuevoPrecio) { precio = nuevoPrecio; }
void Planta::establecerRiegoDias(int nuevosDias) { riegoDias = nuevosDias; }

void Planta::mostrarBase() const {
    std::cout << std::fixed << std::setprecision(2)
              << "  - " << especie
              << " | Altura: " << alturaCm << " cm"
              << " | Riego: c/" << riegoDias << " dias"
              << " | Luz: " << luz
              << " | Precio: S/ " << precio;
}

PlantaTrepadora::PlantaTrepadora(std::string especie,
                                 double alturaCm,
                                 int riegoDias,
                                 std::string luz,
                                 double precio,
                                 std::string tipoSoporte)
    : Planta(std::move(especie), SectorVivero::Trepadoras, alturaCm, riegoDias, std::move(luz), precio),
      tipoSoporte(std::move(tipoSoporte)) {}

std::unique_ptr<Planta> PlantaTrepadora::clonar() const {
    return std::make_unique<PlantaTrepadora>(*this);
}

void PlantaTrepadora::mostrar() const {
    mostrarBase();
    std::cout << " | Soporte: " << tipoSoporte << "\n";
}

ArbolNormal::ArbolNormal(std::string especie,
                         double alturaCm,
                         int riegoDias,
                         std::string luz,
                         double precio,
                         std::string tipoCopa)
    : Planta(std::move(especie), SectorVivero::ArbolesNormales, alturaCm, riegoDias, std::move(luz), precio),
      tipoCopa(std::move(tipoCopa)) {}

std::unique_ptr<Planta> ArbolNormal::clonar() const {
    return std::make_unique<ArbolNormal>(*this);
}

void ArbolNormal::mostrar() const {
    mostrarBase();
    std::cout << " | Copa: " << tipoCopa << "\n";
}

PlantaOrnamental::PlantaOrnamental(std::string especie,
                                   double alturaCm,
                                   int riegoDias,
                                   std::string luz,
                                   double precio,
                                   std::string colorFlor)
    : Planta(std::move(especie), SectorVivero::Ornamentales, alturaCm, riegoDias, std::move(luz), precio),
      colorFlor(std::move(colorFlor)) {}

std::unique_ptr<Planta> PlantaOrnamental::clonar() const {
    return std::make_unique<PlantaOrnamental>(*this);
}

void PlantaOrnamental::mostrar() const {
    mostrarBase();
    std::cout << " | Color flor: " << colorFlor << "\n";
}

Bonsai::Bonsai(std::string especie,
               double alturaCm,
               int riegoDias,
               std::string luz,
               double precio,
               int edadAnios,
               std::string estilo)
    : Planta(std::move(especie), SectorVivero::Bonsais, alturaCm, riegoDias, std::move(luz), precio),
      edadAnios(edadAnios),
      estilo(std::move(estilo)) {}

std::unique_ptr<Planta> Bonsai::clonar() const {
    return std::make_unique<Bonsai>(*this);
}

void Bonsai::mostrar() const {
    mostrarBase();
    std::cout << " | Edad: " << edadAnios << " anios"
              << " | Estilo: " << estilo << "\n";
}

void Bonsai::establecerEdadAnios(int nuevaEdad) {
    edadAnios = nuevaEdad;
}
