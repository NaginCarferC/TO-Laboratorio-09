#include "GestorRepositorios.h"
#include <iostream>

int main() {
    GestorRepositorios& gestorA = GestorRepositorios::obtenerInstancia();
    GestorRepositorios& gestorB = GestorRepositorios::obtenerInstancia();

    std::cout << "Gestor Singleton A: " << &gestorA << "\n";
    std::cout << "Gestor Singleton B: " << &gestorB << "\n";
    std::cout << "Misma instancia Singleton: " << (&gestorA == &gestorB ? "Si" : "No") << "\n\n";

    RepositorioCliente& repoAna = gestorA.obtenerRepositorio("CLI-01", "Ana Torres", CalificacionCliente::A);
    RepositorioCliente& repoAnaMismo = gestorB.obtenerRepositorio("CLI-01");
    RepositorioCliente& repoLuis = gestorA.obtenerRepositorio("CLI-02", "Luis Perez", CalificacionCliente::B);
    RepositorioCliente& repoEmpresa = gestorA.obtenerRepositorio("CLI-03", "Comercial Sur", CalificacionCliente::C);

    std::cout << "Repositorio Ana (1): " << &repoAna << "\n";
    std::cout << "Repositorio Ana (2): " << &repoAnaMismo << "\n";
    std::cout << "Repositorio Luis   : " << &repoLuis << "\n";
    std::cout << "Repositorio Empresa: " << &repoEmpresa << "\n\n";

    repoAna.abrirCuenta("CTA-AHO-01", "ahorro", 5000.0);
    repoAna.abrirCuenta("CTA-PLU-01", "pluss", 3000.0);
    repoAna.abrirCuenta("CTA-TC-01", "tarjeta_credito", 4000.0);

    repoLuis.abrirCuenta("CTA-JOV-01", "joven", 1500.0);
    repoLuis.vincularCuentaMancomunada("CTA-AHO-01");

    repoEmpresa.abrirCuenta("CTA-EMP-01", "empresarial", 12000.0);
    repoEmpresa.abrirCuenta("CTA-TC-02", "tarjeta_credito", 8000.0);

    repoAna.ejecutarOperacion("CTA-PLU-01", "transferencia_nacional", "2026-11-10", 500.0, false, "Pago servicios");
    repoAna.ejecutarOperacion("CTA-TC-01", "compra_credito", "2026-11-15", 1000.0, true, "Compra laptop");
    repoAna.ejecutarOperacion("CTA-AHO-01", "prestamo_personal", "2026-11-20", 1200.0, true, "Prestamo rapido");

    repoLuis.ejecutarOperacion("CTA-JOV-01", "transferencia_nacional", "2026-11-18", 200.0, false, "Envio familiar");
    repoLuis.adelantarDeuda("CTA-AHO-01", "2026-11-24", 500.0);

    repoEmpresa.ejecutarOperacion("CTA-EMP-01", "transferencia_nacional", "2026-11-22", 2000.0, false, "Pago proveedor");
    repoEmpresa.ejecutarOperacion("CTA-TC-02", "compra_credito", "2026-11-26", 1000.0, true, "Insumos oficina");

    gestorA.registrarTipoCuenta("preferencial", "Cuenta Preferencial");
    gestorA.registrarOperacion({
        "adelanto_sueldo",
        "Adelanto de Sueldo",
        6.0,
        12.0,
        true,
        [](const std::string&, CalificacionCliente cal) {
            return cal == CalificacionCliente::A ? 6.0 : 12.0;
        }
    });

    repoAna.ejecutarOperacion("CTA-AHO-01", "adelanto_sueldo", "2026-11-27", 400.0, true, "Adelanto sin permiso");
    repoAna.otorgarConsentimientoNuevasOpciones(true);
    repoAna.ejecutarOperacion("CTA-AHO-01", "adelanto_sueldo", "2026-11-28", 400.0, true, "Adelanto autorizado");

    repoAna.liquidarDeuda("CTA-TC-01", "2026-11-29");

    repoAna.imprimirEstadoCuentaGlobal("2026-11-25");
    repoAna.imprimirEstadoCuentaPorTipo("tarjeta_credito", "2026-11-30");
    repoLuis.imprimirEstadoCuentaGlobal("2026-11-30");
    repoEmpresa.imprimirEstadoCuentaPorTipo("empresarial", "2026-11-30");

    return 0;
}
