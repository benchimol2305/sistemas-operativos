#include <iostream>
#include <fstream>
#include "planificador.h"

using namespace std;

int main() {
    Planificador planificador;
    int opcion;
    int quantum = 4;
    
    cout << "=== SISTEMA DE PLANIFICACION DE ACTIVIDADES ===" << endl;
    cout << "1. Usar datos de la tabla proporcionada" << endl;
    cout << "2. Ingresar datos manualmente" << endl;
    cout << "3. Leer datos desde archivo CSV existente" << endl;
    cout << "Seleccione opcion: ";
    cin >> opcion;
    
    if (opcion == 1) {
        // Crear el archivo CSV con los datos de la tabla
        ofstream archivo("datos.csv");
        if (archivo.is_open()) {
            archivo << "Actividad,ti,t" << endl;
            archivo << "A,2,17" << endl;
            archivo << "B,9,47" << endl;
            archivo << "C,8,14" << endl;
            archivo << "D,7,32" << endl;
            archivo << "E,6,48" << endl;
            archivo << "F,5,23" << endl;
            archivo << "G,40,13" << endl;
            archivo << "H,4,37" << endl;
            archivo << "I,39,24" << endl;
            archivo << "J,38,4" << endl;
            archivo << "K,37,25" << endl;
            archivo << "L,36,34" << endl;
            archivo << "M,35,26" << endl;
            archivo << "N,34,38" << endl;
            archivo << "O,33,15" << endl;
            archivo << "P,32,31" << endl;
            archivo << "Q,31,42" << endl;
            archivo << "R,30,21" << endl;
            archivo << "S,3,45" << endl;
            archivo << "T,29,43" << endl;
            archivo << "U,28,36" << endl;
            archivo << "V,27,22" << endl;
            archivo << "W,26,49" << endl;
            archivo << "X,25,18" << endl;
            archivo << "Y,24,39" << endl;
            archivo << "Z,23,27" << endl;
            archivo << "A1,22,46" << endl;
            archivo << "B1,21,16" << endl;
            archivo << "C1,20,30" << endl;
            archivo << "D1,19,44" << endl;
            archivo << "E1,18,35" << endl;
            archivo << "F1,17,20" << endl;
            archivo << "G1,16,50" << endl;
            archivo << "H1,15,19" << endl;
            archivo << "I1,14,33" << endl;
            archivo << "J1,13,41" << endl;
            archivo << "K1,12,28" << endl;
            archivo << "L1,11,40" << endl;
            archivo << "M1,10,29" << endl;
            archivo.close();
            cout << "Archivo 'datos.csv' creado exitosamente." << endl;
        } else {
            cout << "Error: No se pudo crear el archivo datos.csv" << endl;
            return 1;
        }
        
        // Ahora leer el archivo recién creado
        if (!planificador.leerDatosDesdeCSV("datos.csv")) {
            cout << "Error al cargar datos del CSV." << endl;
            return 1;
        }
    } 
    else if (opcion == 2) {
        planificador.ingresarDatosManual();
    }
    else if (opcion == 3) {
        string nombre_archivo;
        cout << "Ingrese el nombre del archivo CSV: ";
        cin >> nombre_archivo;
        
        if (!planificador.leerDatosDesdeCSV(nombre_archivo)) {
            cout << "Error al cargar datos del CSV." << endl;
            return 1;
        }
    }
    else {
        cout << "Opcion no valida." << endl;
        return 1;
    }
    
    cout << "\nIngrese el quantum para Round Robin (por defecto 4): ";
    cin >> quantum;
    if (quantum <= 0) quantum = 4;
    
    // Ejecutar los tres métodos
    cout << "\nEjecutando FIFO..." << endl;
    ResultadoPlanificacion resultado_fifo = planificador.FIFO();
    
    cout << "Ejecutando LIFO..." << endl;
    ResultadoPlanificacion resultado_lifo = planificador.LIFO();
    
    cout << "Ejecutando Round Robin (Q=" << quantum << ")..." << endl;
    ResultadoPlanificacion resultado_rr = planificador.RoundRobin(quantum);
    
    // Mostrar resultados
    planificador.mostrarResultados(resultado_fifo, "FIFO");
    planificador.mostrarResultados(resultado_lifo, "LIFO");
    planificador.mostrarResultados(resultado_rr, "ROUND ROBIN");
    
    // Comparar métodos
    planificador.compararMetodos(resultado_fifo, resultado_lifo, resultado_rr);
    
    // Generar archivos CSV
    planificador.generarCSV(resultado_fifo, "resultados_fifo.csv", "FIFO");
    planificador.generarCSV(resultado_lifo, "resultados_lifo.csv", "LIFO");
    planificador.generarCSV(resultado_rr, "resultados_rr.csv", "RoundRobin");
    
    cout << "\nProceso completado. Revise los archivos CSV generados." << endl;
    
    return 0;
}