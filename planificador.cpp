#include "planificador.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// Implementación de Actividad CORREGIDA
Actividad::Actividad(string nom, int ti, int ta) {
    nombre = nom;
    tiempo_inicial = ti;
    tiempo_actividad = ta;
    tiempo_final = 0;
    T = 0;
    E = 0;
    I = 0.0f;
    tiempo_restante = ta;
}

// Implementación de ResultadoPlanificacion CORREGIDA
ResultadoPlanificacion::ResultadoPlanificacion(int num_actividades) {
    cantidad = num_actividades;
    actividades = new Actividad[cantidad];
    promedio_T = 0.0;
    promedio_E = 0.0;
    promedio_I = 0.0;
    tiempo_ejecucion = 0.0;
}

ResultadoPlanificacion::~ResultadoPlanificacion() {
    delete[] actividades;
}

// Implementación de Planificador
Planificador::Planificador() {
    actividades = nullptr;
    cantidad_actividades = 0;
}

Planificador::~Planificador() {
    if (actividades != nullptr) {
        delete[] actividades;
    }
}

bool Planificador::leerDatosDesdeCSV(string nombre_archivo) {
    ifstream archivo(nombre_archivo);
    
    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir el archivo " << nombre_archivo << endl;
        return false;
    }
    
    string linea;
    int contador = 0;
    
    // Contar líneas con datos
    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.find(',') != string::npos) {
            contador++;
        }
    }
    
    cantidad_actividades = contador - 1; // Restar 1 por el encabezado
    
    // Volver al inicio del archivo
    archivo.clear();
    archivo.seekg(0);
    
    // Leer encabezado
    getline(archivo, linea);
    
    // Crear arreglo de actividades
    actividades = new Actividad[cantidad_actividades];
    
    // Leer datos
    int indice = 0;
    while (getline(archivo, linea) && indice < cantidad_actividades) {
        stringstream ss(linea);
        string nombre, token;
        int ti = 0, t = 0;
        
        // Leer nombre (primera columna)
        if (getline(ss, nombre, ',')) {
            // Limpiar nombre de espacios
            nombre.erase(0, nombre.find_first_not_of(" \t"));
            nombre.erase(nombre.find_last_not_of(" \t") + 1);
        }
        
        // Leer tiempo inicial
        if (getline(ss, token, ',')) {
            // Limpiar token
            token.erase(remove(token.begin(), token.end(), '('), token.end());
            token.erase(remove(token.begin(), token.end(), ')'), token.end());
            token.erase(remove(token.begin(), token.end(), ' '), token.end());
            if (!token.empty()) {
                ti = stoi(token);
            }
        }
        
        // Leer tiempo de actividad
        if (getline(ss, token, ',')) {
            // Limpiar token
            token.erase(remove(token.begin(), token.end(), '('), token.end());
            token.erase(remove(token.begin(), token.end(), ')'), token.end());
            token.erase(remove(token.begin(), token.end(), ' '), token.end());
            if (!token.empty()) {
                t = stoi(token);
            }
        }
        
        actividades[indice] = Actividad(nombre, ti, t);
        indice++;
    }
    
    archivo.close();
    cout << "Datos cargados desde CSV: " << cantidad_actividades << " actividades" << endl;
    return true;
}

void Planificador::ingresarDatosManual() {
    cout << "Ingrese la cantidad de actividades: ";
    cin >> cantidad_actividades;
    
    actividades = new Actividad[cantidad_actividades];
    
    for (int i = 0; i < cantidad_actividades; i++) {
        string nombre;
        int ti, t;
        
        cout << "\nActividad " << (i + 1) << ":" << endl;
        cout << "Nombre: ";
        cin >> nombre;
        cout << "Tiempo inicial (ti): ";
        cin >> ti;
        cout << "Tiempo de actividad (t): ";
        cin >> t;
        
        actividades[i] = Actividad(nombre, ti, t);
    }
}

ResultadoPlanificacion Planificador::FIFO() {
    auto inicio = chrono::high_resolution_clock::now();
    
    ResultadoPlanificacion resultado(cantidad_actividades);
    
    // Copiar actividades
    for (int i = 0; i < cantidad_actividades; i++) {
        resultado.actividades[i] = actividades[i];
    }
    
    // Ordenar por tiempo inicial (FIFO) - método burbuja
    for (int i = 0; i < cantidad_actividades - 1; i++) {
        for (int j = i + 1; j < cantidad_actividades; j++) {
            if (resultado.actividades[i].tiempo_inicial > resultado.actividades[j].tiempo_inicial) {
                // Intercambiar
                Actividad temp = resultado.actividades[i];
                resultado.actividades[i] = resultado.actividades[j];
                resultado.actividades[j] = temp;
            }
        }
    }
    
    // Calcular tiempos
    int tiempo_actual = 0;
    double suma_T = 0, suma_E = 0, suma_I = 0;
    
    for (int i = 0; i < cantidad_actividades; i++) {
        Actividad& act = resultado.actividades[i];
        
        if (tiempo_actual < act.tiempo_inicial) {
            tiempo_actual = act.tiempo_inicial;
        }
        
        act.tiempo_final = tiempo_actual + act.tiempo_actividad;
        act.T = act.tiempo_final - act.tiempo_inicial;
        act.E = act.T - act.tiempo_actividad;
        act.I = static_cast<float>(act.tiempo_actividad) / act.T;
        
        suma_T += act.T;
        suma_E += act.E;
        suma_I += act.I;
        
        tiempo_actual = act.tiempo_final;
    }
    
    // Calcular promedios
    resultado.promedio_T = suma_T / cantidad_actividades;
    resultado.promedio_E = suma_E / cantidad_actividades;
    resultado.promedio_I = suma_I / cantidad_actividades;
    
    auto fin = chrono::high_resolution_clock::now();
    chrono::duration<double> duracion = fin - inicio;
    resultado.tiempo_ejecucion = duracion.count();
    
    return resultado;
}

ResultadoPlanificacion Planificador::LIFO() {
    auto inicio = chrono::high_resolution_clock::now();
    
    ResultadoPlanificacion resultado(cantidad_actividades);
    
    // Copiar actividades
    for (int i = 0; i < cantidad_actividades; i++) {
        resultado.actividades[i] = actividades[i];
    }
    
    // Ordenar por tiempo inicial descendente (LIFO) - método burbuja
    for (int i = 0; i < cantidad_actividades - 1; i++) {
        for (int j = i + 1; j < cantidad_actividades; j++) {
            if (resultado.actividades[i].tiempo_inicial < resultado.actividades[j].tiempo_inicial) {
                // Intercambiar
                Actividad temp = resultado.actividades[i];
                resultado.actividades[i] = resultado.actividades[j];
                resultado.actividades[j] = temp;
            }
        }
    }
    
    // Calcular tiempos
    int tiempo_actual = 0;
    double suma_T = 0, suma_E = 0, suma_I = 0;
    
    for (int i = 0; i < cantidad_actividades; i++) {
        Actividad& act = resultado.actividades[i];
        
        if (tiempo_actual < act.tiempo_inicial) {
            tiempo_actual = act.tiempo_inicial;
        }
        
        act.tiempo_final = tiempo_actual + act.tiempo_actividad;
        act.T = act.tiempo_final - act.tiempo_inicial;
        act.E = act.T - act.tiempo_actividad;
        act.I = static_cast<float>(act.tiempo_actividad) / act.T;
        
        suma_T += act.T;
        suma_E += act.E;
        suma_I += act.I;
        
        tiempo_actual = act.tiempo_final;
    }
    
    // Calcular promedios
    resultado.promedio_T = suma_T / cantidad_actividades;
    resultado.promedio_E = suma_E / cantidad_actividades;
    resultado.promedio_I = suma_I / cantidad_actividades;
    
    auto fin = chrono::high_resolution_clock::now();
    chrono::duration<double> duracion = fin - inicio;
    resultado.tiempo_ejecucion = duracion.count();
    
    return resultado;
}

ResultadoPlanificacion Planificador::RoundRobin(int quantum) {
    auto inicio = chrono::high_resolution_clock::now();
    
    ResultadoPlanificacion resultado(cantidad_actividades);
    
    // Copiar actividades y inicializar tiempos restantes
    for (int i = 0; i < cantidad_actividades; i++) {
        resultado.actividades[i] = actividades[i];
        resultado.actividades[i].tiempo_restante = actividades[i].tiempo_actividad;
        resultado.actividades[i].tiempo_final = 0;
    }
    
    // Ordenar por tiempo inicial - método burbuja
    for (int i = 0; i < cantidad_actividades - 1; i++) {
        for (int j = i + 1; j < cantidad_actividades; j++) {
            if (resultado.actividades[i].tiempo_inicial > resultado.actividades[j].tiempo_inicial) {
                // Intercambiar
                Actividad temp = resultado.actividades[i];
                resultado.actividades[i] = resultado.actividades[j];
                resultado.actividades[j] = temp;
            }
        }
    }
    
    // Simulación de Round Robin
    int tiempo_actual = 0;
    bool terminado = false;
    
    while (!terminado) {
        terminado = true;
        
        for (int i = 0; i < cantidad_actividades; i++) {
            Actividad& act = resultado.actividades[i];
            
            // Si la actividad ha llegado y no ha terminado
            if (act.tiempo_inicial <= tiempo_actual && act.tiempo_restante > 0) {
                terminado = false;
                
                // Ejecutar por quantum o hasta que termine
                int tiempo_ejecucion = (quantum < act.tiempo_restante) ? quantum : act.tiempo_restante;
                tiempo_actual += tiempo_ejecucion;
                act.tiempo_restante -= tiempo_ejecucion;
                
                // Si terminó, calcular tiempo final
                if (act.tiempo_restante == 0) {
                    act.tiempo_final = tiempo_actual;
                }
            }
        }
    }
    
    // Calcular T, E, I
    double suma_T = 0, suma_E = 0, suma_I = 0;
    
    for (int i = 0; i < cantidad_actividades; i++) {
        Actividad& act = resultado.actividades[i];
        
        act.T = act.tiempo_final - act.tiempo_inicial;
        act.E = act.T - act.tiempo_actividad;
        if (act.T > 0) {
            act.I = static_cast<float>(act.tiempo_actividad) / act.T;
        } else {
            act.I = 0.0f;
        }
        
        suma_T += act.T;
        suma_E += act.E;
        suma_I += act.I;
    }
    
    // Calcular promedios
    resultado.promedio_T = suma_T / cantidad_actividades;
    resultado.promedio_E = suma_E / cantidad_actividades;
    resultado.promedio_I = suma_I / cantidad_actividades;
    
    auto fin = chrono::high_resolution_clock::now();
    chrono::duration<double> duracion = fin - inicio;
    resultado.tiempo_ejecucion = duracion.count();
    
    return resultado;
}

void Planificador::mostrarResultados(const ResultadoPlanificacion& resultado, string metodo) {
    cout << "\n=== RESULTADOS " << metodo << " ===" << endl;
    cout << "==================================================================================" << endl;
    cout << left << setw(5) << "Act" << setw(6) << "ti" << setw(6) << "t" 
         << setw(6) << "tf" << setw(6) << "T" << setw(6) << "E" << setw(10) << "I" << endl;
    cout << "==================================================================================" << endl;
    
    for (int i = 0; i < resultado.cantidad; i++) {
        const Actividad& act = resultado.actividades[i];
        cout << left << setw(5) << act.nombre 
             << setw(6) << act.tiempo_inicial 
             << setw(6) << act.tiempo_actividad
             << setw(6) << act.tiempo_final
             << setw(6) << act.T
             << setw(6) << act.E
             << setw(10) << fixed << setprecision(4) << act.I << endl;
    }
    
    cout << "==================================================================================" << endl;
    cout << "PROMEDIOS - T: " << fixed << setprecision(2) << resultado.promedio_T
         << ", E: " << resultado.promedio_E 
         << ", I: " << resultado.promedio_I << endl;
    cout << "Tiempo de ejecucion: " << resultado.tiempo_ejecucion << " segundos" << endl;
}

void Planificador::compararMetodos(ResultadoPlanificacion& fifo, ResultadoPlanificacion& lifo, ResultadoPlanificacion& rr) {
    cout << "\n=== COMPARACION DE METODOS ===" << endl;
    cout << "==================================================" << endl;
    cout << left << setw(10) << "METODO" << setw(8) << "Prom T" 
         << setw(8) << "Prom E" << setw(8) << "Prom I" 
         << setw(12) << "Tiempo Ejec" << endl;
    cout << "==================================================" << endl;
    
    cout << left << setw(10) << "FIFO" << setw(8) << fixed << setprecision(2) << fifo.promedio_T
         << setw(8) << fifo.promedio_E << setw(8) << fifo.promedio_I
         << setw(12) << fifo.tiempo_ejecucion << endl;
    
    cout << left << setw(10) << "LIFO" << setw(8) << lifo.promedio_T
         << setw(8) << lifo.promedio_E << setw(8) << lifo.promedio_I
         << setw(12) << lifo.tiempo_ejecucion << endl;
    
    cout << left << setw(10) << "RR" << setw(8) << rr.promedio_T
         << setw(8) << rr.promedio_E << setw(8) << rr.promedio_I
         << setw(12) << rr.tiempo_ejecucion << endl;
    cout << "==================================================" << endl;
    
    // Determinar el mejor método (menor promedio de T y E es mejor)
    string mejor_metodo = "FIFO";
    double mejor_puntaje = fifo.promedio_T + fifo.promedio_E;
    
    if ((lifo.promedio_T + lifo.promedio_E) < mejor_puntaje) {
        mejor_metodo = "LIFO";
        mejor_puntaje = lifo.promedio_T + lifo.promedio_E;
    }
    
    if ((rr.promedio_T + rr.promedio_E) < mejor_puntaje) {
        mejor_metodo = "Round Robin";
        mejor_puntaje = rr.promedio_T + rr.promedio_E;
    }
    
    cout << "\nMEJOR METODO: " << mejor_metodo << endl;
    cout << "Puntaje (T+E): " << mejor_puntaje << endl;
}

void Planificador::generarCSV(const ResultadoPlanificacion& resultado, string nombre_archivo, string metodo) {
    ofstream archivo(nombre_archivo);
    
    if (!archivo.is_open()) {
        cout << "Error al crear el archivo CSV: " << nombre_archivo << endl;
        return;
    }
    
    // Encabezado
    archivo << "Metodo,Actividad,ti,t,tf,T,E,I" << endl;
    
    // Datos
    for (int i = 0; i < resultado.cantidad; i++) {
        const Actividad& act = resultado.actividades[i];
        archivo << metodo << "," << act.nombre << "," << act.tiempo_inicial << ","
                << act.tiempo_actividad << "," << act.tiempo_final << ","
                << act.T << "," << act.E << "," << fixed << setprecision(4) << act.I << endl;
    }
    
    // Promedios
    archivo << "PROMEDIOS,,,," << resultado.promedio_T << ","
            << resultado.promedio_E << "," << resultado.promedio_I << endl;
    
    archivo.close();
    cout << "Archivo CSV generado: " << nombre_archivo << endl;
}