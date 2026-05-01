#include <iostream>
#include <mysql.h>
#include <string>
using namespace std;

MYSQL* conn;


void conectar() {
    conn = mysql_init(0);
    conn = mysql_real_connect(conn, "localhost", "root", "1201", "universidad", 3306, NULL, 0);

    if (conn) {
        cout << "Conexion exitosa\n";
    }
    else {
        cout << "Error de conexion\n";
        exit(1);
    }
}


void ejecutarSQL(string sql) {
    if (mysql_query(conn, sql.c_str())) {
        cout << "Error: " << mysql_error(conn) << endl;
    }
    else {
        cout << "Operacion realizada\n";
    }
}


void listarAlumnos() {
    string sql =
        "SELECT a.id, a.nombres, a.apellidos, a.carnet, "
        "c.nombre, s.nombre "
        "FROM alumnos a "
        "LEFT JOIN alumnos_cursos ac ON a.id = ac.alumno_id "
        "LEFT JOIN cursos c ON ac.curso_id = c.id "
        "LEFT JOIN alumnos_seccion ase ON a.id = ase.alumno_id "
        "LEFT JOIN secciones s ON ase.seccion_id = s.id";

    mysql_query(conn, sql.c_str());
    MYSQL_RES* res = mysql_store_result(conn);
    MYSQL_ROW row;

    cout << "\nID | Nombre | Apellido | Carnet | Curso | Seccion\n";

    while ((row = mysql_fetch_row(res))) {
        cout << row[0] << " | "
            << row[1] << " | "
            << row[2] << " | "
            << row[3] << " | "
            << (row[4] ? row[4] : "Sin curso") << " | "
            << (row[5] ? row[5] : "Sin seccion") << endl;
    }
}

// INSERTAR ALUMNO
void insertarAlumno() {
    string n, a, c;
    cout << "Nombres: "; cin >> n;
    cout << "Apellidos: "; cin >> a;
    cout << "Carnet: "; cin >> c;

    string sql = "INSERT INTO alumnos(nombres, apellidos, carnet) VALUES('"
        + n + "','" + a + "','" + c + "')";
    ejecutarSQL(sql);
}

// ACTUALIZAR ALUMNO
void actualizarAlumno() {
    int id;
    string n;
    cout << "ID: "; cin >> id;
    cout << "Nuevo nombre: "; cin >> n;

    string sql = "UPDATE alumnos SET nombres='" + n + "' WHERE id=" + to_string(id);
    ejecutarSQL(sql);
}


void eliminarAlumno() {
    int id;
    cout << "ID: "; cin >> id;

    string sql = "DELETE FROM alumnos WHERE id=" + to_string(id);
    ejecutarSQL(sql);
}

void insertarCurso() {
    string n, c;
    cout << "Nombre: "; cin >> n;
    cout << "Codigo: "; cin >> c;

    ejecutarSQL("INSERT INTO cursos(nombre, codigo) VALUES('" + n + "','" + c + "')");
}

//ASIGNAR CURSO
void asignarCurso() {
    int a, c;
    cout << "ID Alumno: "; cin >> a;
    cout << "ID Curso: "; cin >> c;

    ejecutarSQL("INSERT INTO alumnos_cursos(alumno_id, curso_id) VALUES("
        + to_string(a) + "," + to_string(c) + ")");
}

// ASIGNAR SECCION
void asignarSeccion() {
    int a, s;
    cout << "ID Alumno: "; cin >> a;
    cout << "ID Seccion: "; cin >> s;

    ejecutarSQL("INSERT INTO alumnos_seccion(alumno_id, seccion_id) VALUES("
        + to_string(a) + "," + to_string(s) + ")");
}

// MENÚ ALUMNOS
void menuAlumnos() {
    int op;
    do {
        cout << "\n1.Listar 2.Insertar 3.Actualizar 4.Eliminar 5.Regresar\n";
        cin >> op;

        switch (op) {
        case 1: listarAlumnos(); break;
        case 2: insertarAlumno(); break;
        case 3: actualizarAlumno(); break;
        case 4: eliminarAlumno(); break;
        }
    } while (op != 5);
}

//MENÚ PRINCIPAL
void menu() {
    int op;
    do {
        cout << "\n===== UNIVERSIDAD =====\n";
        cout << "1.Alumnos\n2.Cursos\n3.Asignar Curso\n4.Asignar Seccion\n5.Salir\n";
        cin >> op;

        switch (op) {
        case 1: menuAlumnos(); break;
        case 2: insertarCurso(); break;
        case 3: asignarCurso(); break;
        case 4: asignarSeccion(); break;
        }

    } while (op != 5);
}


int main() {
    conectar();
    menu();
    mysql_close(conn);
    return 0;
}