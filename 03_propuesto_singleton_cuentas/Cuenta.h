#ifndef CUENTA_H
#define CUENTA_H

#include "TiposFinancieros.h"
#include <string>
#include <vector>

class Cuenta {
public:
    Cuenta(std::string idCuenta,
           std::string tipoCuenta,
           double saldoInicial,
           bool mancomunada,
           std::vector<std::string> titulares);

    const std::string& obtenerId() const;
    const std::string& obtenerTipo() const;
    bool esMancomunada() const;
    const std::vector<std::string>& obtenerTitulares() const;
    double obtenerSaldo() const;
    double obtenerDeuda() const;

    void agregarTitular(const std::string& idCliente);
    void depositar(const std::string& fecha, double monto, const std::string& detalle);
    bool registrarOperacionConInteres(const std::string& fecha,
                                      const std::string& tipoOperacion,
                                      double monto,
                                      double tasaPorcentaje,
                                      bool generaDeuda,
                                      const std::string& detalle);
    double adelantarDeuda(const std::string& fecha, double monto);
    double liquidarDeuda(const std::string& fecha);
    std::vector<Movimiento> obtenerMovimientosHasta(const std::string& fechaCorte) const;

private:
    std::string idCuenta;
    std::string tipoCuenta;
    bool mancomunada;
    std::vector<std::string> titulares;
    double saldo;
    double deudaPendiente;
    std::vector<Movimiento> movimientos;
};

#endif
