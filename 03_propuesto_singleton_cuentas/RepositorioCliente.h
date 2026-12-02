#ifndef REPOSITORIO_CLIENTE_H
#define REPOSITORIO_CLIENTE_H

#include "Cuenta.h"
#include "TiposFinancieros.h"
#include <memory>
#include <string>
#include <vector>

class GestorRepositorios;

class RepositorioCliente {
public:
    RepositorioCliente(const RepositorioCliente&) = delete;
    RepositorioCliente& operator=(const RepositorioCliente&) = delete;

    const std::string& obtenerIdCliente() const;
    const std::string& obtenerNombre() const;
    CalificacionCliente obtenerCalificacion() const;
    void establecerCalificacion(CalificacionCliente nuevaCalificacion);
    void otorgarConsentimientoNuevasOpciones(bool acepta);
    bool tieneConsentimiento() const;

    std::shared_ptr<Cuenta> abrirCuenta(const std::string& idCuenta,
                                        const std::string& tipoCuenta,
                                        double saldoInicial);
    bool vincularCuentaMancomunada(const std::string& idCuenta);

    bool ejecutarOperacion(const std::string& idCuenta,
                           const std::string& codigoOperacion,
                           const std::string& fecha,
                           double monto,
                           bool generaDeuda,
                           const std::string& detalle);

    bool depositarEnCuenta(const std::string& idCuenta,
                           const std::string& fecha,
                           double monto,
                           const std::string& detalle);

    double adelantarDeuda(const std::string& idCuenta,
                          const std::string& fecha,
                          double monto);

    double liquidarDeuda(const std::string& idCuenta,
                         const std::string& fecha);

    void imprimirEstadoCuentaGlobal(const std::string& fechaCorte) const;
    void imprimirEstadoCuentaPorTipo(const std::string& tipoCuenta,
                                     const std::string& fechaCorte) const;

private:
    friend class GestorRepositorios;

    RepositorioCliente(std::string idCliente,
                       std::string nombreCliente,
                       CalificacionCliente calificacion,
                       GestorRepositorios& gestor);

    std::shared_ptr<Cuenta> buscarCuentaPropia(const std::string& idCuenta) const;
    void imprimirResumenCuenta(const Cuenta& cuenta, const std::string& fechaCorte) const;

    std::string idCliente;
    std::string nombreCliente;
    CalificacionCliente calificacion;
    bool consentimientoNuevasOpciones;
    GestorRepositorios& gestor;
    std::vector<std::shared_ptr<Cuenta>> cuentas;
};

#endif
