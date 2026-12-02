#ifndef TIPOS_FINANCIEROS_H
#define TIPOS_FINANCIEROS_H

#include <string>
#include <functional>

enum class CalificacionCliente {
    A,
    B,
    C
};

struct Movimiento {
    std::string fecha;
    std::string idCuenta;
    std::string tipoOperacion;
    double montoBase;
    double tasaPorcentaje;
    double interesGenerado;
    std::string detalle;
};

struct PoliticaOperacion {
    std::string codigo;
    std::string descripcion;
    double tasaMinima;
    double tasaMaxima;
    bool requiereConsentimiento;
    std::function<double(const std::string&, CalificacionCliente)> calcularTasa;
};

#endif
