#include <iostream>
#include <string>

using namespace std;

const int MAX_PERSONAS = 100;
const int MAX_MATERIAS = 10;
const int MAX_CALIFICACIONES = 10;

class Materia {
private:
    string nombre;
    string clave;
    int creditos;

public:
    Materia() : nombre(""), clave(""), creditos(0) {}

    Materia(string n, string c, int cr) : nombre(""), clave(""), creditos(0) {
        setNombre(n);
        setClave(c);
        setCreditos(cr);
    }

    void setNombre(const string &n) { if (!n.empty()) nombre = n; }
    string getNombre() const { return nombre; }
    void setClave(const string &c) { if (!c.empty()) clave = c; }
    string getClave() const { return clave; }
    void setCreditos(int cr) { if (cr >= 0) creditos = cr; }
    int getCreditos() const { return creditos; }
};

class Calificacion {
private:
    string claveMateria;
    double nota;

public:
    Calificacion() : claveMateria(""), nota(0.0) {}

    Calificacion(string clave, double n) : claveMateria(""), nota(0.0) {
        setClaveMateria(clave);
        setNota(n);
    }

    void setClaveMateria(const string &c) { if (!c.empty()) claveMateria = c; }
    string getClaveMateria() const { return claveMateria; }
    void setNota(double n) { if (n >= 0.0 && n <= 10.0) nota = n; }
    double getNota() const { return nota; }
};

class Persona {
protected:
    string nombre;
    int edad;

public:
    Persona() : nombre(""), edad(0) {}
    Persona(string n, int e) : nombre(n), edad(e) {}

    virtual ~Persona() {}

    void setNombre(const string &n) { if (!n.empty()) nombre = n; }
    string getNombre() const { return nombre; }
    void setEdad(int e) { if (e >= 0) edad = e; }
    int getEdad() const { return edad; }

    virtual void mostrar() const {
        cout << "Nombre: " << nombre << "\n";
        cout << "Edad: " << edad << "\n";
    }
};

class Alumno : public Persona {
private:
    string matricula;
    Materia materias[MAX_MATERIAS];
    Calificacion calificaciones[MAX_CALIFICACIONES];
    int numMaterias;
    int numCalificaciones;

public:
    Alumno() : Persona(), matricula(""), numMaterias(0), numCalificaciones(0) {}

    Alumno(string n, int e, string m)
        : Persona(n, e), matricula(m), numMaterias(0), numCalificaciones(0) {}

    ~Alumno() override {}

    void setMatricula(const string &m) { if (!m.empty()) matricula = m; }
    string getMatricula() const { return matricula; }

    void agregarMateria(const Materia &m) {
        if (numMaterias < MAX_MATERIAS) {
            materias[numMaterias] = m;
            numMaterias++;
        }
    }

    int buscarMateria(const string &clave) const {
        for (int i = 0; i < numMaterias; i++) {
            if (materias[i].getClave() == clave) return i;
        }
        return -1;
    }

    bool registrarCalificacion(const string &clave, double nota) {
        if (buscarMateria(clave) == -1) return false;
        if (numCalificaciones >= MAX_CALIFICACIONES) return false;
        calificaciones[numCalificaciones] = Calificacion(clave, nota);
        numCalificaciones++;
        return true;
    }

    void mostrarHistorial() const {
        if (numMaterias == 0) {
            cout << "El alumno no tiene materias registradas.\n";
            return;
        }
        cout << "\n--- Historial academico de " << nombre << " ---\n";
        for (int i = 0; i < numMaterias; i++) {
            cout << "- " << materias[i].getNombre()
                 << " (" << materias[i].getClave() << "): ";
            double nota = -1.0;
            for (int j = 0; j < numCalificaciones; j++) {
                if (calificaciones[j].getClaveMateria() == materias[i].getClave()) {
                    nota = calificaciones[j].getNota();
                    break;
                }
            }
            if (nota < 0.0) cout << "sin calificacion\n";
            else cout << nota << "\n";
        }
    }

    void mostrar() const override {
        cout << "Alumno\n";
        Persona::mostrar();
        cout << "Matricula: " << matricula << "\n";
        cout << "Materias registradas: " << numMaterias << "\n";
    }
};

class Maestro : public Persona {
private:
    string especialidad;

public:
    Maestro() : Persona(), especialidad("") {}
    Maestro(string n, int e, string esp) : Persona(n, e), especialidad(esp) {}
    ~Maestro() override {}

    void setEspecialidad(const string &e) { if (!e.empty()) especialidad = e; }
    string getEspecialidad() const { return especialidad; }

    void mostrar() const override {
        cout << "Maestro\n";
        Persona::mostrar();
        cout << "Especialidad: " << especialidad << "\n";
    }
};

class Administrador : public Persona {
private:
    string departamento;

public:
    Administrador() : Persona(), departamento("") {}
    Administrador(string n, int e, string d) : Persona(n, e), departamento(d) {}
    ~Administrador() override {}

    void setDepartamento(const string &d) { if (!d.empty()) departamento = d; }
    string getDepartamento() const { return departamento; }

    void mostrar() const override {
        cout << "Administrador\n";
        Persona::mostrar();
        cout << "Departamento: " << departamento << "\n";
    }
};

void registrarPersona(Persona *personas[], int &numPersonas);
void mostrarTodas(Persona *personas[], int numPersonas);
Alumno *buscarAlumno(Persona *personas[], int numPersonas, const string &nombre);
void agregarMateria(Persona *personas[], int numPersonas);
void registrarCalificacion(Persona *personas[], int numPersonas);
void mostrarHistorial(Persona *personas[], int numPersonas);
void menu(Persona *personas[], int &numPersonas);

int main() {
    Persona *personas[MAX_PERSONAS];
    int numPersonas = 0;

    menu(personas, numPersonas);

    for (int i = 0; i < numPersonas; i++) {
        delete personas[i];
    }
    return 0;
}

void registrarPersona(Persona *personas[], int &numPersonas) {
    if (numPersonas >= MAX_PERSONAS) {
        cout << "No hay espacio para mas personas.\n";
        return;
    }

    int tipo = 0;
    cout << "Tipo de persona:\n";
    cout << "1 Alumno\n";
    cout << "2 Maestro\n";
    cout << "3 Administrador\n";
    cout << "Selecciona: ";
    cin >> tipo;
    cin.ignore();

    string nombre;
    int edad = 0;
    cout << "Nombre: ";
    getline(cin, nombre);
    cout << "Edad: ";
    cin >> edad;
    cin.ignore();

    switch (tipo) {
        case 1: {
            string matricula;
            cout << "Matricula: ";
            getline(cin, matricula);
            personas[numPersonas] = new Alumno(nombre, edad, matricula);
            break;
        }
        case 2: {
            string especialidad;
            cout << "Especialidad: ";
            getline(cin, especialidad);
            personas[numPersonas] = new Maestro(nombre, edad, especialidad);
            break;
        }
        case 3: {
            string departamento;
            cout << "Departamento: ";
            getline(cin, departamento);
            personas[numPersonas] = new Administrador(nombre, edad, departamento);
            break;
        }
        default:
            cout << "Tipo invalido.\n";
            return;
    }

    numPersonas++;
    cout << "Persona registrada (" << numPersonas << ").\n";
}

void mostrarTodas(Persona *personas[], int numPersonas) {
    if (numPersonas == 0) {
        cout << "No hay personas registradas.\n";
        return;
    }

    for (int i = 0; i < numPersonas; i++) {
        cout << "\n--- Persona " << i + 1 << " ---\n";
        personas[i]->mostrar();
    }
}

Alumno *buscarAlumno(Persona *personas[], int numPersonas, const string &nombre) {
    for (int i = 0; i < numPersonas; i++) {
        Alumno *a = dynamic_cast<Alumno *>(personas[i]);
        if (a != nullptr && a->getNombre() == nombre) {
            return a;
        }
    }
    return nullptr;
}

void agregarMateria(Persona *personas[], int numPersonas) {
    cin.ignore();
    string nombre;
    cout << "Nombre del alumno: ";
    getline(cin, nombre);

    Alumno *a = buscarAlumno(personas, numPersonas, nombre);
    if (a == nullptr) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    string nombreMateria, clave;
    int creditos = 0;
    cout << "Nombre de la materia: ";
    getline(cin, nombreMateria);
    cout << "Clave de la materia: ";
    getline(cin, clave);
    cout << "Creditos: ";
    cin >> creditos;
    cin.ignore();

    a->agregarMateria(Materia(nombreMateria, clave, creditos));
    cout << "Materia agregada a " << a->getNombre() << ".\n";
}

void registrarCalificacion(Persona *personas[], int numPersonas) {
    cin.ignore();
    string nombre;
    cout << "Nombre del alumno: ";
    getline(cin, nombre);

    Alumno *a = buscarAlumno(personas, numPersonas, nombre);
    if (a == nullptr) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    string clave;
    double nota = 0.0;
    cout << "Clave de la materia: ";
    getline(cin, clave);
    cout << "Nota (0-10): ";
    cin >> nota;
    cin.ignore();

    if (a->registrarCalificacion(clave, nota)) {
        cout << "Calificacion registrada.\n";
    } else {
        cout << "No se pudo registrar: materia inexistente o sin espacio.\n";
    }
}

void mostrarHistorial(Persona *personas[], int numPersonas) {
    cin.ignore();
    string nombre;
    cout << "Nombre del alumno: ";
    getline(cin, nombre);

    Alumno *a = buscarAlumno(personas, numPersonas, nombre);
    if (a == nullptr) {
        cout << "Alumno no encontrado.\n";
        return;
    }

    a->mostrarHistorial();
}

void menu(Persona *personas[], int &numPersonas) {
    int opcion = 0;

    do {
        cout << "\n===== MENU =====\n";
        cout << "1 Registrar persona (alumno / maestro / administrador)\n";
        cout << "2 Mostrar todas las personas\n";
        cout << "3 Agregar materia a un alumno\n";
        cout << "4 Registrar calificacion a un alumno\n";
        cout << "5 Mostrar historial academico de un alumno\n";
        cout << "6 Salir\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: registrarPersona(personas, numPersonas); break;
            case 2: mostrarTodas(personas, numPersonas); break;
            case 3: agregarMateria(personas, numPersonas); break;
            case 4: registrarCalificacion(personas, numPersonas); break;
            case 5: mostrarHistorial(personas, numPersonas); break;
            case 6: cout << "Saliendo del sistema...\n"; break;
            default: cout << "Opcion invalida.\n"; break;
        }
    } while (opcion != 6);
}
