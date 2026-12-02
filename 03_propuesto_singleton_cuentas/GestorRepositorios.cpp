#include "GestorRepositorios.h"

GestorRepositorios::GestorRepositorios() {
    inicializarCatalogoBase();
}

GestorRepositorios& GestorRepositorios::obtenerInstancia() {
    static GestorRepositorios instancia;
    return instancia;
}

void GestorRepositorios::inicializarCatalogoBase() {
    registrarTipoCuenta("ahorro", "Cuenta de Ahorro");
    registrarTipoCuenta("joven", "Cuenta Joven");
    registrarTipoCuenta("pluss", "Cuenta Pluss");
    registrarTipoCuenta("empresarial", "Cuenta Empresarial");
    registrarTipoCuenta("tarjeta_credito", "Tarjeta de Credito");

    registrarOperacion({
        "prestamo_personal",
        "Prestamo Personal",
        8.0,
        10.0,
        false,
        [](const std::string&, CalificacionCliente cal) {
            if (cal == CalificacionCliente::A) return 8.0;
            if (cal == CalificacionCliente::B) return 9.0;
            return 10.0;
        }
    });

    registrarOperacion({
        "transferencia_nacional",
        "Transferencia Nacional",
        0.5,
        4.0,
        false,
        [](const std::string& tipoCuenta, CalificacionCliente) {
            if (tipoCuenta == "pluss") return 0.5;
            if (tipoCuenta == "joven") return 1.0;
            if (tipoCuenta == "ahorro") return 1.5;
            if (tipoCuenta == "empresarial") return 2.5;
            if (tipoCuenta == "tarjeta_credito") return 4.0;
            return 2.0;
        }
    });

    registrarOperacion({
        "compra_credito",
        "Compra con Tarjeta de Credito",
        15.0,
        25.0,
        false,
        [](const std::string& tipoCuenta, CalificacionCliente cal) {
            if (tipoCuenta != "tarjeta_credito") return 18.0;
            if (cal == CalificacionCliente::A) return 15.0;
            if (cal == CalificacionCliente::B) return 20.0;
            return 25.0;
        }
    });
}

RepositorioCliente& GestorRepositorios::obtenerRepositorio(
    const std::string& idCliente,
    const std::string& nombreCliente,
    CalificacionCliente calificacion) {
    auto it = repositoriosPorCliente.find(idCliente);
    if (it == repositoriosPorCliente.end()) {
        auto repo = std::unique_ptr<RepositorioCliente>(
            new RepositorioCliente(idCliente, nombreCliente, calificacion, *this));
        auto res = repositoriosPorCliente.emplace(idCliente, std::move(repo));
        return *(res.first->second);
    }
    return *(it->second);
}

void GestorRepositorios::registrarTipoCuenta(const std::string& codigo,
                                             const std::string& nombreVisible) {
    tiposCuenta[codigo] = nombreVisible;
}

bool GestorRepositorios::existeTipoCuenta(const std::string& codigo) const {
    return tiposCuenta.find(codigo) != tiposCuenta.end();
}

std::string GestorRepositorios::obtenerNombreTipoCuenta(const std::string& codigo) const {
    auto it = tiposCuenta.find(codigo);
    return it != tiposCuenta.end() ? it->second : codigo;
}

void GestorRepositorios::registrarOperacion(const PoliticaOperacion& politica) {
    politicasOperacion[politica.codigo] = politica;
}

const PoliticaOperacion* GestorRepositorios::buscarOperacion(const std::string& codigo) const {
    auto it = politicasOperacion.find(codigo);
    return it != politicasOperacion.end() ? &it->second : nullptr;
}

std::shared_ptr<Cuenta> GestorRepositorios::crearCuentaCompartida(
    const std::string& idCuenta,
    const std::string& tipoCuenta,
    double saldoInicial,
    const std::string& idTitularInicial) {
    if (cuentasGlobales.find(idCuenta) != cuentasGlobales.end()) {
        return nullptr;
    }
    auto cuenta = std::make_shared<Cuenta>(
        idCuenta, tipoCuenta, saldoInicial, false, std::vector<std::string>{idTitularInicial});
    cuentasGlobales[idCuenta] = cuenta;
    return cuenta;
}

std::shared_ptr<Cuenta> GestorRepositorios::buscarCuentaGlobal(const std::string& idCuenta) const {
    auto it = cuentasGlobales.find(idCuenta);
    return it != cuentasGlobales.end() ? it->second : nullptr;
}
