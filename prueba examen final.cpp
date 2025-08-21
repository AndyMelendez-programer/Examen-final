#include <iostream>
#include <string>
using namespace std;


string correosUsados[100];   
int totalCorreos = 0;

string nombresUsados[100];   
int totalNombres = 0;


bool correoUnico(string correo) {
    for (int i = 0; i < totalCorreos; i++) {
        if (correosUsados[i] == correo) return false;
    }
    correosUsados[totalCorreos++] = correo;
    return true;
}

bool nombreProyectoUnico(string nombre) {
    for (int i = 0; i < totalNombres; i++) {
        if (nombresUsados[i] == nombre) return false;
    }
    nombresUsados[totalNombres++] = nombre;
    return true;
}


class Empleado {
private:
    int carnet;
    string nombre;
    int anioNacimiento;
    string categoria;
    double salario;
    string direccion;
    string telefono;
    string correo;
    bool empleadoValido; // Nuevo atributo para validar si se pudo crear

public:
    Empleado() {
        empleadoValido = false;
    }

    Empleado(int c, string n, int anio, string cat, double s, string dir, string tel, string cor) {
        empleadoValido = true; // Inicialmente asumimos que será válido
        
        // Validación de edad - CRÍTICA: Si es menor, no se puede contratar
        int edad = 2025 - anio;
        if (edad < 18) {
            cout << "ERROR: No se puede contratar a un menor de edad. Edad: " << edad << " años" << endl;
            cout << "El empleado " << n << " NO fue creado." << endl;
            empleadoValido = false;
            return; // Salir del constructor sin crear el empleado
        }

        // Si llegamos aquí, la edad es válida, continuamos con las demás validaciones
        carnet = c;
        nombre = n;
        anioNacimiento = anio;

        // Validación de salario
        if (s <= 0) {
            salario = 250000; // Salario por defecto si no se especifica
        } else if (s < 250000) {
            cout << "Salario ajustado al mínimo permitido: 250,000" << endl;
            salario = 250000;
        } else if (s > 500000) {
            cout << "Salario ajustado al máximo permitido: 500,000" << endl;
            salario = 500000;
        } else {
            salario = s;
        }

        // Validación de categoría
        if (cat != "Administrador" && cat != "Operario" && cat != "Peon") {
            cout << "Categoría inválida. Se asigna 'Peon' por defecto." << endl;
            categoria = "Peon";
        } else {
            categoria = cat;
        }

        // Validación de dirección
        direccion = (dir == "") ? "San Jose" : dir;
        telefono = tel;

        // Validación de correo único
        if (!correoUnico(cor)) {
            cout << "El correo ya existe. Se asigna correo_default@empresa.com" << endl;
            correo = "correo_default@empresa.com";
        } else {
            correo = cor;
        }
    }

    // Método para verificar si el empleado es válido
    bool esValido() {
        return empleadoValido;
    }

    // Métodos para consultar datos
    int getCarnet() { return carnet; }
    string getNombre() { return nombre; }
    int getAnioNacimiento() { return anioNacimiento; }
    string getCategoria() { return categoria; }
    double getSalario() { return salario; }
    string getDireccion() { return direccion; }
    string getTelefono() { return telefono; }
    string getCorreo() { return correo; }

    // Métodos para modificar datos
    void setNombre(string n) { nombre = n; }
    void setAnioNacimiento(int anio) { 
        int edad = 2025 - anio;
        if (edad >= 18) {
            anioNacimiento = anio; 
        } else {
            cout << "No se puede asignar edad menor a 18 años." << endl;
        }
    }
    void setCategoria(string cat) { 
        if (cat == "Administrador" || cat == "Operario" || cat == "Peon") {
            categoria = cat; 
        } else {
            cout << "Categoría inválida. No se modificó." << endl;
        }
    }
    void setSalario(double s) { 
        if (s >= 250000 && s <= 500000) {
            salario = s; 
        } else {
            cout << "Salario fuera del rango permitido (250,000 - 500,000). No se modificó." << endl;
        }
    }
    void setDireccion(string dir) { direccion = dir; }
    void setTelefono(string tel) { telefono = tel; }

    void mostrarInfo() {
        cout << "Carnet: " << carnet << " | Nombre: " << nombre
             << " | Año Nacimiento: " << anioNacimiento << " | Categoria: " << categoria 
             << " | Salario: " << salario << " | Direccion: " << direccion 
             << " | Telefono: " << telefono << " | Correo: " << correo << endl;
    }
};


class Proyecto {
private:
    int codigo;
    string nombre;
    string fechaInicio;
    string fechaFin;

public:
    Proyecto() {}

    Proyecto(int cod, string nom, string inicio, string fin) {
        codigo = cod;

        // Validación de nombre único
        if (!nombreProyectoUnico(nom)) {
            cout << "El nombre del proyecto ya existe. Se asigna 'Proyecto_Default'" << endl;
            nombre = "Proyecto_Default";
        } else {
            nombre = nom;
        }

        fechaInicio = inicio;
        fechaFin = fin;
    }

    // Métodos para consultar datos
    int getCodigo() { return codigo; }
    string getNombre() { return nombre; }
    string getFechaInicio() { return fechaInicio; }
    string getFechaFin() { return fechaFin; }

    // Métodos para modificar datos
    void setNombre(string nom) { 
        if (nombreProyectoUnico(nom)) {
            nombre = nom; 
        } else {
            cout << "El nombre del proyecto ya existe. No se modificó." << endl;
        }
    }
    void setFechaInicio(string fecha) { fechaInicio = fecha; }
    void setFechaFin(string fecha) { fechaFin = fecha; }

    void mostrarInfo() {
        cout << "Codigo: " << codigo << " | Nombre: " << nombre
             << " | Inicio: " << fechaInicio << " | Fin: " << fechaFin << endl;
    }
};


class Asignacion {
private:
    int carnetEmpleado;
    int codigoProyecto;
    string fechaAsignacion;

public:
    Asignacion() {}

    Asignacion(int ce, int cp, string fecha) {
        carnetEmpleado = ce;
        codigoProyecto = cp;
        fechaAsignacion = fecha;
    }

    int getCarnetEmpleado() { return carnetEmpleado; }
    int getCodigoProyecto() { return codigoProyecto; }
    string getFechaAsignacion() { return fechaAsignacion; }

    void mostrarInfo() {
        cout << "Empleado " << carnetEmpleado << " asignado al Proyecto " 
             << codigoProyecto << " en fecha " << fechaAsignacion << endl;
    }
};


class Gestor {
private:
    Empleado empleados[100];
    Proyecto proyectos[100];
    Asignacion asignaciones[200];
    int totalEmpleados = 0;
    int totalProyectos = 0;
    int totalAsignaciones = 0;

public:
    void agregarEmpleado(Empleado e) {
        if (!e.esValido()) {
            cout << "No se puede agregar el empleado: no cumple los requisitos de edad." << endl;
            return;
        }
        
        if (totalEmpleados < 100) {
            empleados[totalEmpleados++] = e;
            cout << "Empleado agregado exitosamente." << endl;
        } else {
            cout << "No se pueden agregar más empleados. Límite alcanzado." << endl;
        }
    }

    void agregarProyecto(Proyecto p) {
        if (totalProyectos < 100) {
            proyectos[totalProyectos++] = p;
            cout << "Proyecto agregado exitosamente." << endl;
        } else {
            cout << "No se pueden agregar más proyectos. Límite alcanzado." << endl;
        }
    }

    bool empleadoExiste(int carnet) {
        for (int i = 0; i < totalEmpleados; i++) {
            if (empleados[i].getCarnet() == carnet) return true;
        }
        return false;
    }

    bool proyectoExiste(int codigo) {
        for (int i = 0; i < totalProyectos; i++) {
            if (proyectos[i].getCodigo() == codigo) return true;
        }
        return false;
    }

    void asignarEmpleadoAProyecto(int carnet, int codigo, string fecha) {
        // Verificar que el empleado existe
        if (!empleadoExiste(carnet)) {
            cout << "ERROR: El empleado con carnet " << carnet << " no existe." << endl;
            return;
        }

        // Verificar que el proyecto existe
        if (!proyectoExiste(codigo)) {
            cout << "ERROR: El proyecto con código " << codigo << " no existe." << endl;
            return;
        }

        // Verificar que no esté ya asignado
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignaciones[i].getCarnetEmpleado() == carnet &&
                asignaciones[i].getCodigoProyecto() == codigo) {
                cout << "ERROR: El empleado ya está asignado a este proyecto." << endl;
                return;
            }
        }

        // Realizar la asignación
        if (totalAsignaciones < 200) {
            asignaciones[totalAsignaciones++] = Asignacion(carnet, codigo, fecha);
            cout << "Asignación realizada con éxito." << endl;
        } else {
            cout << "No se pueden realizar más asignaciones. Límite alcanzado." << endl;
        }
    }

    void listarEmpleadosDeProyecto(int codigo) {
        cout << endl << "--- Empleados en proyecto " << codigo << " ---" << endl;
        bool encontrado = false;
        
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignaciones[i].getCodigoProyecto() == codigo) {
                for (int j = 0; j < totalEmpleados; j++) {
                    if (empleados[j].getCarnet() == asignaciones[i].getCarnetEmpleado()) {
                        empleados[j].mostrarInfo();
                        encontrado = true;
                    }
                }
            }
        }
        
        if (!encontrado) {
            cout << "No hay empleados asignados a este proyecto." << endl;
        }
    }

    void listarProyectosDeEmpleado(int carnet) {
        cout << endl << "--- Proyectos del empleado " << carnet << " ---" << endl;
        bool encontrado = false;
        
        for (int i = 0; i < totalAsignaciones; i++) {
            if (asignaciones[i].getCarnetEmpleado() == carnet) {
                for (int j = 0; j < totalProyectos; j++) {
                    if (proyectos[j].getCodigo() == asignaciones[i].getCodigoProyecto()) {
                        proyectos[j].mostrarInfo();
                        encontrado = true;
                    }
                }
            }
        }
        
        if (!encontrado) {
            cout << "Este empleado no está asignado a ningún proyecto." << endl;
        }
    }

    void listarTodosEmpleados() {
        cout << endl << "--- LISTA DE TODOS LOS EMPLEADOS ---" << endl;
        for (int i = 0; i < totalEmpleados; i++) {
            empleados[i].mostrarInfo();
        }
    }

    void listarTodosProyectos() {
        cout << endl << "--- LISTA DE TODOS LOS PROYECTOS ---" << endl;
        for (int i = 0; i < totalProyectos; i++) {
            proyectos[i].mostrarInfo();
        }
    }

    void listarTodasAsignaciones() {
        cout << endl << "--- LISTA DE TODAS LAS ASIGNACIONES ---" << endl;
        for (int i = 0; i < totalAsignaciones; i++) {
            asignaciones[i].mostrarInfo();
        }
    }
};


int main() {
    Gestor gestor;

    cout << "=== SISTEMA DE GESTIÓN DE EMPLEADOS Y PROYECTOS ===" << endl;
    cout << endl << "--- CREANDO EMPLEADOS ---" << endl;

    // Crear 3 empleados válidos
    Empleado e1(1, "Carlos Rodríguez", 1990, "Administrador", 400000, "Heredia", "88888888", "carlos@mail.com");
    Empleado e2(2, "Ana Morales", 1980, "Operario", 300000, "", "77777777", "ana@mail.com");
    Empleado e3(3, "Luis Vargas", 1985, "Peon", 350000, "Cartago", "66666666", "luis@mail.com");

    gestor.agregarEmpleado(e1);
    gestor.agregarEmpleado(e2);
    gestor.agregarEmpleado(e3);

    cout << endl << "--- CREANDO PROYECTOS ---" << endl;

    // Crear 2 proyectos
    Proyecto p1(100, "Edificio Central", "2025-01-01", "2025-12-31");
    Proyecto p2(200, "Puente Norte", "2025-03-01", "2026-03-01");

    gestor.agregarProyecto(p1);
    gestor.agregarProyecto(p2);

    cout << endl << "--- REALIZANDO ASIGNACIONES ---" << endl;

    // Asignaciones
    gestor.asignarEmpleadoAProyecto(1, 100, "2025-08-20");
    gestor.asignarEmpleadoAProyecto(2, 100, "2025-08-21");
    gestor.asignarEmpleadoAProyecto(3, 200, "2025-08-22");
    gestor.asignarEmpleadoAProyecto(1, 200, "2025-08-23"); // Carlos en ambos proyectos

    // Intentar asignación duplicada (debe fallar)
    cout << endl << "--- PROBANDO ASIGNACIÓN DUPLICADA ---" << endl;
    gestor.asignarEmpleadoAProyecto(1, 100, "2025-08-24");

    // Listar empleados de proyecto 100
    gestor.listarEmpleadosDeProyecto(100);

    // Listar proyectos de empleado 1
    gestor.listarProyectosDeEmpleado(1);

    // Mostrar resumen completo
    gestor.listarTodosEmpleados();
    gestor.listarTodosProyectos();
    gestor.listarTodasAsignaciones();

    cout << endl << "--- PROBANDO VALIDACIONES ---" << endl;
    
    // Probar empleado menor de edad (NO se debe crear)
    cout << endl << "Intentando crear empleado menor de edad:" << endl;
    Empleado e4(4, "Joven Menor", 2010, "Peon", 250000, "Alajuela", "55555555", "joven@mail.com");
    gestor.agregarEmpleado(e4);

    // Probar correo duplicado
    cout << endl << "Intentando crear empleado con correo duplicado:" << endl;
    Empleado e5(5, "María López", 1992, "Administrador", 450000, "Puntarenas", "44444444", "carlos@mail.com");
    gestor.agregarEmpleado(e5);

    // Probar proyecto con nombre duplicado
    cout << endl << "Intentando crear proyecto con nombre duplicado:" << endl;
    Proyecto p3(300, "Edificio Central", "2025-06-01", "2025-12-01");
    gestor.agregarProyecto(p3);

    return 0;
}
