#ifndef GESTOR_REPOSITORIOS_H
#define GESTOR_REPOSITORIOS_H

#include "Cuenta.h"
#include "RepositorioCliente.h"
#include "TiposFinancieros.h"
#include <memory>
#include <string>
#include <unordered_map>

class GestorRepositorios {
public:
    static GestorRepositorios& obtenerInstancia();

    GestorRepositorios(const GestorRepositorios&) = delete;
    GestorRepositorios& operator=(const GestorRepositorios&) = delete;

    RepositorioCliente& obtenerRepositorio(
        const std::string& idCliente,
        const std::string& nombreCliente = "Cliente",
        CalificacionCliente calificacion = CalificacionCliente::B);

    void registrarTipoCuenta(const std::string& codigo, const std::string& nombreVisible);
    bool existeTipoCuenta(const std::string& codigo) const;
    std::string obtenerNombreTipoCuenta(const std::string& codigo) const;

    void registrarOperacion(const PoliticaOperacion& politica);
    const PoliticaOperacion* buscarOperacion(const std::string& codigo) const;

    std::shared_ptr<Cuenta> crearCuentaCompartida(const std::string& idCuenta,
                                                  const std::string& tipoCuenta,
                                                  double saldoInicial,
                                                  const std::string& idTitularInicial);
    std::shared_ptr<Cuenta> buscarCuentaGlobal(const std::string& idCuenta) const;

private:
    GestorRepositorios();
    ~GestorRepositorios() = default;

    void inicializarCatalogoBase();

    std::unordered_map<std::string, std::unique_ptr<RepositorioCliente>> repositoriosPorCliente;
    std::unordered_map<std::string, std::shared_ptr<Cuenta>> cuentasGlobales;
    std::unordered_map<std::string, std::string> tiposCuenta;
    std::unordered_map<std::string, PoliticaOperacion> politicasOperacion;
};

#endif
