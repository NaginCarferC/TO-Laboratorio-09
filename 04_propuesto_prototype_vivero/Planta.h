#ifndef PLANTA_H
#define PLANTA_H

#include <memory>
#include <string>

enum class SectorVivero {
    Trepadoras,
    ArbolesNormales,
    Ornamentales,
    Bonsais
};

std::string sectorATexto(SectorVivero sector);

class Planta {
public:
    Planta(std::string especie,
           SectorVivero sector,
           double alturaCm,
           int riegoDias,
           std::string luz,
           double precio);

    Planta(const Planta&) = default;
    virtual ~Planta() = default;

    virtual std::unique_ptr<Planta> clonar() const = 0;
    virtual void mostrar() const = 0;

    SectorVivero obtenerSector() const;
    const std::string& obtenerEspecie() const;
    void establecerAlturaCm(double nuevaAltura);
    void establecerPrecio(double nuevoPrecio);
    void establecerRiegoDias(int nuevosDias);

protected:
    void mostrarBase() const;

    std::string especie;
    SectorVivero sector;
    double alturaCm;
    int riegoDias;
    std::string luz;
    double precio;
};

class PlantaTrepadora : public Planta {
public:
    PlantaTrepadora(std::string especie,
                    double alturaCm,
                    int riegoDias,
                    std::string luz,
                    double precio,
                    std::string tipoSoporte);

    PlantaTrepadora(const PlantaTrepadora&) = default;
    std::unique_ptr<Planta> clonar() const override;
    void mostrar() const override;

private:
    std::string tipoSoporte;
};

class ArbolNormal : public Planta {
public:
    ArbolNormal(std::string especie,
                double alturaCm,
                int riegoDias,
                std::string luz,
                double precio,
                std::string tipoCopa);

    ArbolNormal(const ArbolNormal&) = default;
    std::unique_ptr<Planta> clonar() const override;
    void mostrar() const override;

private:
    std::string tipoCopa;
};

class PlantaOrnamental : public Planta {
public:
    PlantaOrnamental(std::string especie,
                     double alturaCm,
                     int riegoDias,
                     std::string luz,
                     double precio,
                     std::string colorFlor);

    PlantaOrnamental(const PlantaOrnamental&) = default;
    std::unique_ptr<Planta> clonar() const override;
    void mostrar() const override;

private:
    std::string colorFlor;
};

class Bonsai : public Planta {
public:
    Bonsai(std::string especie,
           double alturaCm,
           int riegoDias,
           std::string luz,
           double precio,
           int edadAnios,
           std::string estilo);

    Bonsai(const Bonsai&) = default;
    std::unique_ptr<Planta> clonar() const override;
    void mostrar() const override;
    void establecerEdadAnios(int nuevaEdad);

private:
    int edadAnios;
    std::string estilo;
};

#endif
