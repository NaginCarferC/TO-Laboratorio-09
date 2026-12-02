#include "RepositorioCliente.h"
#include "GestorRepositorios.h"
#include <iomanip>
#include <iostream>

RepositorioCliente::RepositorioCliente(std::string idCliente,
                                       std::string nombreCliente,
                                       CalificacionCliente calificacion,
                                       GestorRepositorios& gestor)
    : idCliente(std::move(idCliente)),
      nombreCliente(std::move(nombreCliente)),
      calificacion(calificacion),
      consentimientoNuevasOpciones(false),
      gestor(gestor) {}

const std::string& RepositorioCliente::obtenerIdCliente() const { return idCliente; }
const std::string& RepositorioCliente::obtenerNombre() const { return nombreCliente; }
CalificacionCliente RepositorioCliente::obtenerCalificacion() const { return calificacion; }

void RepositorioCliente::establecerCalificacion(CalificacionCliente nuevaCalificacion) {
    calificacion = nuevaCalificacion;
}

void RepositorioCliente::otorgarConsentimientoNuevasOpciones(bool acepta) {
    consentimientoNuevasOpciones = acepta;
}

bool RepositorioCliente::tieneConsentimiento() const {
    return consentimientoNuevasOpciones;
}

std::shared_ptr<Cuenta> RepositorioCliente::abrirCuenta(const std::string& idCuenta,
                                                        const std::string& tipoCuenta,
                                                        double saldoInicial) {
    if (!gestor.existeTipoCuenta(tipoCuenta)) {
        std::cout << "[Error] Tipo de cuenta no registrado: " << tipoCuenta << "\n";
        return nullptr;
    }
    auto cuenta = gestor.crearCuentaCompartida(idCuenta, tipoCuenta, saldoInicial, idCliente);
    if (cuenta != nullptr) {
        cuentas.push_back(cuenta);
    }
    return cuenta;
}

bool RepositorioCliente::vincularCuentaMancomunada(const std::string& idCuenta) {
    auto cuenta = gestor.buscarCuentaGlobal(idCuenta);
    if (cuenta == nullptr) {
        return false;
    }
    if (buscarCuentaPropia(idCuenta) == nullptr) {
        cuenta->agregarTitular(idCliente);
        cuentas.push_back(cuenta);
    }
    return true;
}

std::shared_ptr<Cuenta> RepositorioCliente::buscarCuentaPropia(const std::string& idCuenta) const {
    for (const auto& cuenta : cuentas) {
        if (cuenta->obtenerId() == idCuenta) {
            return cuenta;
        }
    }
    return nullptr;
}

bool RepositorioCliente::ejecutarOperacion(const std::string& idCuenta,
                                           const std::string& codigoOperacion,
                                           const std::string& fecha,
                                           double monto,
                                           bool generaDeuda,
                                           const std::string& detalle) {
    auto cuenta = buscarCuentaPropia(idCuenta);
    if (cuenta == nullptr) {
        std::cout << "[Error] Cuenta no encontrada en repositorio de " << idCliente << "\n";
        return false;
    }

    const PoliticaOperacion* politica = gestor.buscarOperacion(codigoOperacion);
    if (politica == nullptr) {
        std::cout << "[Error] Operacion no registrada: " << codigoOperacion << "\n";
        return false;
    }

    if (politica->requiereConsentimiento && !consentimientoNuevasOpciones) {
        std::cout << "[Aviso] El cliente " << nombreCliente
                  << " no dio consentimiento para " << politica->descripcion << "\n";
        return false;
    }

    double tasa = politica->calcularTasa(cuenta->obtenerTipo(), calificacion);
    bool ok = cuenta->registrarOperacionConInteres(
        fecha, politica->codigo, monto, tasa, generaDeuda, detalle);

    if (!ok) {
        std::cout << "[Error] Saldo insuficiente en cuenta " << idCuenta << "\n";
    }
    return ok;
}

bool RepositorioCliente::depositarEnCuenta(const std::string& idCuenta,
                                           const std::string& fecha,
                                           double monto,
                                           const std::string& detalle) {
    auto cuenta = buscarCuentaPropia(idCuenta);
    if (cuenta == nullptr) {
        return false;
    }
    cuenta->depositar(fecha, monto, detalle);
    return true;
}

double RepositorioCliente::adelantarDeuda(const std::string& idCuenta,
                                          const std::string& fecha,
                                          double monto) {
    auto cuenta = buscarCuentaPropia(idCuenta);
    if (cuenta == nullptr) {
        return 0.0;
    }
    return cuenta->adelantarDeuda(fecha, monto);
}

double RepositorioCliente::liquidarDeuda(const std::string& idCuenta,
                                         const std::string& fecha) {
    auto cuenta = buscarCuentaPropia(idCuenta);
    if (cuenta == nullptr) {
        return 0.0;
    }
    return cuenta->liquidarDeuda(fecha);
}

void RepositorioCliente::imprimirResumenCuenta(const Cuenta& cuenta,
                                               const std::string& fechaCorte) const {
    std::cout << "  Cuenta " << cuenta.obtenerId()
              << " | Tipo: " << gestor.obtenerNombreTipoCuenta(cuenta.obtenerTipo())
              << " | Mancomunada: " << (cuenta.esMancomunada() ? "Si" : "No")
              << " | Titulares: " << cuenta.obtenerTitulares().size() << "\n";
    std::cout << std::fixed << std::setprecision(2)
              << "  Saldo actual: S/ " << cuenta.obtenerSaldo()
              << " | Deuda pendiente: S/ " << cuenta.obtenerDeuda() << "\n";

    std::cout << "  Movimientos hasta corte " << fechaCorte << ":\n";
    auto movimientos = cuenta.obtenerMovimientosHasta(fechaCorte);
    if (movimientos.empty()) {
        std::cout << "    Sin movimientos registrados.\n";
    } else {
        for (const auto& m : movimientos) {
            std::cout << "    [" << m.fecha << "] " << m.tipoOperacion
                      << " | Base: S/ " << m.montoBase
                      << " | Interes (" << m.tasaPorcentaje << "%): S/ " << m.interesGenerado
                      << " | " << m.detalle << "\n";
        }
    }
    std::cout << "\n";
}

void RepositorioCliente::imprimirEstadoCuentaGlobal(const std::string& fechaCorte) const {
    std::cout << "=== ESTADO DE CUENTA GLOBAL (" << nombreCliente
              << " | Corte: " << fechaCorte << ") ===\n";
    for (const auto& cuenta : cuentas) {
        imprimirResumenCuenta(*cuenta, fechaCorte);
    }
}

void RepositorioCliente::imprimirEstadoCuentaPorTipo(const std::string& tipoCuenta,
                                                     const std::string& fechaCorte) const {
    std::cout << "=== ESTADO POR TIPO [" << gestor.obtenerNombreTipoCuenta(tipoCuenta)
              << "] (" << nombreCliente << " | Corte: " << fechaCorte << ") ===\n";
    bool encontrada = false;
    for (const auto& cuenta : cuentas) {
        if (cuenta->obtenerTipo() == tipoCuenta) {
            imprimirResumenCuenta(*cuenta, fechaCorte);
            encontrada = true;
        }
    }
    if (!encontrada) {
        std::cout << "  No registra cuentas de este tipo.\n\n";
    }
}
