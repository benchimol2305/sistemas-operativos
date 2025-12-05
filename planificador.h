#ifndef PLANIFICADOR_H
#define PLANIFICADOR_H

#include <string>
#include <chrono>

using namespace std;

// Estructura para representar una actividad/proceso
struct Actividad {
    string nombre;
    int tiempo_inicial;     // ti
    int tiempo_actividad;   // t
    int tiempo_final;       // tf
    int T;                  // T = tf - ti
    int E;                  // E = T - t
    float I;                // I = t / T
    int tiempo_restante;    // Para Round Robin
    
    // Constructor
    Actividad(string nom = "", int ti = 0, int ta = 0);
};

// Estructura para almacenar resultados de la planificación
struct ResultadoPlanificacion {
    Actividad* actividades;  // Arreglo de actividades
    int cantidad;
    double promedio_T;
    double promedio_E;
    double promedio_I;
    double tiempo_ejecucion;
    
    ResultadoPlanificacion(int num_actividades);
    ~ResultadoPlanificacion();
};

// Clase principal del planificador
class Planificador {
private:
    Actividad* actividades;  // Arreglo de actividades
    int cantidad_actividades;
    
public:
    // Constructor y destructor
    Planificador();
    ~Planificador();
    
    // Métodos principales
    bool leerDatosDesdeCSV(string nombre_archivo);
    void ingresarDatosManual();
    ResultadoPlanificacion FIFO();
    ResultadoPlanificacion LIFO();
    ResultadoPlanificacion RoundRobin(int quantum);
    void mostrarResultados(const ResultadoPlanificacion& resultado, string metodo);
    void compararMetodos(ResultadoPlanificacion& fifo, ResultadoPlanificacion& lifo, ResultadoPlanificacion& rr);
    void generarCSV(const ResultadoPlanificacion& resultado, string nombre_archivo, string metodo);
};

#endif