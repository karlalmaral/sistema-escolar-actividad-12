# Sistema Escolar - Actividad 12: Herencia

Duodécima actividad del curso de POO en C++. Se introduce la **herencia** con
una clase base `Persona` y tres clases derivadas.

## 🎯 Temas

- Clase base y clase derivada.
- Herencia `public`.
- Modificador `protected`.
- Constructores y destructores virtuales.
- Arreglo de punteros a la base.

## 📋 Ejercicio

Crear:

```text
Persona
├── Alumno
├── Maestro
└── Administrador
```

Cada uno tendrá:

- nombre
- edad

Y atributos propios:

- Alumno → matrícula
- Maestro → especialidad
- Administrador → departamento

Agregar una opción para registrar cualquiera de los tres.

## 🗂️ Estructura

```text
actividad-12/
├── src/
│   └── main.cpp
├── Makefile
├── README.md
└── .gitignore
```

## 🚀 Compilar y ejecutar

```bash
make
./programa
```

## 🧠 Notas de implementación

- `Persona` declara `nombre` y `edad` como `protected` para que las clases
  derivadas puedan acceder directamente.
- El destructor de `Persona` es `virtual` porque se manejan objetos derivados a
  través de punteros `Persona*` (evita fugas de memoria al hacer `delete`).
- `Alumno` conserva la **composición** de la Actividad 11 (`Materia` y
  `Calificacion`) y añade `matricula`.
- El menú usa un arreglo de punteros `Persona* personas[100]`, lo que permite
  almacenar alumnos, maestros y administradores en una sola colección.
- Las operaciones académicas localizan al alumno con `dynamic_cast<Alumno*>`.
- Al salir se libera cada objeto con `delete`.

## 🖥️ Ejemplo de ejecución

```text
===== MENU =====
1 Registrar persona (alumno / maestro / administrador)
2 Mostrar todas las personas
3 Agregar materia a un alumno
4 Registrar calificacion a un alumno
5 Mostrar historial academico de un alumno
6 Salir
Selecciona una opcion: 2

--- Persona 1 ---
Alumno
Nombre: Ana
Edad: 20
Matricula: A001
Materias registradas: 0
```

## 👤 Autor

Karla Almaral — karlaracely.almaral@icloud.com

## 📄 Licencia

Uso académico.
