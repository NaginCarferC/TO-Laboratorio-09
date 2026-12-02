#include "Cuenta.h"
#include <algorithm>

Cuenta::Cuenta(std::string idCuenta,
               std::string tipoCuenta,
               double saldoInicial,
               bool mancomunada,
               std::vector<std::string> titulares)
    : idCuenta(std::move(idCuenta)),
      tipoCuenta(std::move(tipoCuenta)),
      mancomunada(mancomunada),
      titulares(std::move(titulares)),
      saldo(saldoInicial),
      deudaPendiente(0.0) {}

const std::string& Cuenta::obtenerId() const { return idCuenta; }
const std::string& Cuenta::obtenerTipo() const { return tipoCuenta; }
bool Cuenta::esMancomunada() const { return mancomunada; }
const std::vector<std::string>& Cuenta::obtenerTitulares() const { return titulares; }
double Cuenta::obtenerSaldo() const { return saldo; }
double Cuenta::obtenerDeuda() const { return deudaPendiente; }

void Cuenta::agregarTitular(const std::string& idCliente) {
    if (std::find(titulares.begin(), titulares.end(), idCliente) == titulares.end()) {
        titulares.push_back(idCliente);
        mancomunada = titulares.size() > 1;
    }
}

void Cuenta::depositar(const std::string& fecha, double monto, const std::string& detalle) {
    if (monto <= 0.0) {
        return;
    }
    saldo += monto;
    movimientos.push_back({fecha, idCuenta, "deposito", monto, 0.0, 0.0, detalle});
}

bool Cuenta::registrarOperacionConInteres(const std::string& fecha,
                                          const std::string& tipoOperacion,
                                          double monto,
                                          double tasaPorcentaje,
                                          bool generaDeuda,
                                          const std::string& detalle) {
    if (monto <= 0.0) {
        return false;
    }
    double interes = monto * (tasaPorcentaje / 100.0);
    double total = monto + interes;

    if (generaDeuda) {
        deudaPendiente += total;
    } else {
        if (saldo < total) {
            return false;
        }
        saldo -= total;
    }

    movimientos.push_back({fecha, idCuenta, tipoOperacion, monto, tasaPorcentaje, interes, detalle});
    return true;
}

double Cuenta::adelantarDeuda(const std::string& fecha, double monto) {
    if (monto <= 0.0 || deudaPendiente <= 0.0) {
        return 0.0;
    }
    double pago = std::min(monto, deudaPendiente);
    if (saldo < pago) {
        pago = std::min(saldo, deudaPendiente);
    }
    if (pago <= 0.0) {
        return 0.0;
    }
    saldo -= pago;
    deudaPendiente -= pago;
    movimientos.push_back({fecha, idCuenta, "adelanto_deuda", pago, 0.0, 0.0, "Pago parcial de deuda"});
    return pago;
}

double Cuenta::liquidarDeuda(const std::string& fecha) {
    if (deudaPendiente <= 0.0 || saldo < deudaPendiente) {
        return 0.0;
    }
    double pago = deudaPendiente;
    saldo -= pago;
    deudaPendiente = 0.0;
    movimientos.push_back({fecha, idCuenta, "liquidacion_deuda", pago, 0.0, 0.0, "Liquidacion total de deuda"});
    return pago;
}

std::vector<Movimiento> Cuenta::obtenerMovimientosHasta(const std::string& fechaCorte) const {
    std::vector<Movimiento> filtrados;
    for (const auto& mov : movimientos) {
        if (mov.fecha <= fechaCorte) {
            filtrados.push_back(mov);
        }
    }
    return filtrados;
}
