#include "gestorarchivos.h"
#include <QDir>
#include <QStringList>
#include <cstdio>
#include <fstream>

using namespace std;

string GestorArchivos::convertir(QString nombre)
{
    QString limpio = nombre.trimmed();
    if (limpio.isEmpty())
        limpio = "Piloto";
    limpio.replace(" ", "_");
    return limpio.toStdString();
}

Jugador GestorArchivos::cargarJugador(QString nombre)
{
    Jugador jugador;
    jugador.setNombre(nombre);

    ifstream archivo("jugadores.txt");
    string nombreArchivo;
    int nivel;
    int puntos;
    int partidas;

    while (archivo >> nombreArchivo >> nivel >> puntos >> partidas) {
        if (nombreArchivo == convertir(nombre)) {
            jugador.setDatos(nivel, puntos, partidas);
            break;
        }
    }
    archivo.close();
    return jugador;
}

void GestorArchivos::guardarJugador(Jugador jugador)
{
    string nombres[MAX_REGISTROS];
    int niveles[MAX_REGISTROS];
    int puntos[MAX_REGISTROS];
    int partidas[MAX_REGISTROS];
    int total = 0;

    ifstream entrada("jugadores.txt");
    string n;
    int nv;
    int p;
    int pt;
    while (total < MAX_REGISTROS - 1 && entrada >> n >> nv >> p >> pt) {
        if (n != convertir(jugador.getNombre())) {
            nombres[total] = n;
            niveles[total] = nv;
            puntos[total] = p;
            partidas[total] = pt;
            total++;
        }
    }
    entrada.close();

    nombres[total] = convertir(jugador.getNombre());
    niveles[total] = jugador.getNivelMaximo();
    puntos[total] = jugador.getPuntosTotales();
    partidas[total] = jugador.getPartidas();
    total++;

    ofstream salida("jugadores.txt");
    for (int i = 0; i < total; i++)
        salida << nombres[i] << " " << niveles[i] << " " << puntos[i] << " " << partidas[i] << endl;
    salida.close();
}

void GestorArchivos::agregarRecord(QString nombre, int nivel, int puntos, int segundos, bool libre)
{
    ofstream archivo(libre ? "records_libre.txt" : "records.txt", ios::app);
    archivo << convertir(nombre) << " " << nivel << " " << puntos << " " << segundos << endl;
    archivo.close();
}

int GestorArchivos::leerRecords(Registro registros[], int maximo, bool libre)
{
    ifstream archivo(libre ? "records_libre.txt" : "records.txt");
    string nombre;
    int nivel;
    int puntos;
    int segundos;
    int total = 0;

    while (total < maximo && archivo >> nombre >> nivel >> puntos >> segundos) {
        registros[total].nombre = QString::fromStdString(nombre).replace("_", " ");
        registros[total].nivel = nivel;
        registros[total].puntos = puntos;
        registros[total].segundos = segundos;
        total++;
    }
    archivo.close();

    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - 1 - i; j++) {
            if (registros[j].puntos < registros[j + 1].puntos) {
                Registro temporal = registros[j];
                registros[j] = registros[j + 1];
                registros[j + 1] = temporal;
            }
        }
    }
    return total;
}

void GestorArchivos::guardarPartida(QString nombre, int nivel, int rescatados, int salud, double combustible,
                                    int tiempo, int puntos)
{
    borrarPartida(nombre);
    ofstream archivo("partidas.txt", ios::app);
    archivo << convertir(nombre) << " " << nivel << " " << rescatados << " " << salud << " " << combustible
            << " " << tiempo << " " << puntos << endl;
    archivo.close();
}

bool GestorArchivos::cargarPartida(QString nombre, int &nivel, int &rescatados, int &salud,
                                   double &combustible, int &tiempo, int &puntos)
{
    ifstream archivo("partidas.txt");
    string n;
    int nv;
    int r;
    int s;
    double c;
    int t;
    int p;

    while (archivo >> n >> nv >> r >> s >> c >> t >> p) {
        if (n == convertir(nombre)) {
            nivel = nv;
            rescatados = r;
            salud = s;
            combustible = c;
            tiempo = t;
            puntos = p;
            archivo.close();
            return true;
        }
    }
    archivo.close();
    return false;
}

void GestorArchivos::borrarTodo()
{
    remove("jugadores.txt");
    remove("records.txt");
    remove("records_libre.txt");
    remove("partidas.txt");
    borrarPartidasGuardadas();
}

void GestorArchivos::borrarPartidasGuardadas()
{
    QDir carpeta(".");
    QStringList guardados = carpeta.entryList(QStringList("partida_*.dat"), QDir::Files);
    for (int i = 0; i < guardados.size(); i++)
        carpeta.remove(guardados[i]);
}

void GestorArchivos::borrarPartida(QString nombre)
{
    string nombres[MAX_REGISTROS];
    string datos[MAX_REGISTROS];
    int total = 0;

    ifstream entrada("partidas.txt");
    string n;
    int nv;
    int r;
    int s;
    double c;
    int t;
    int p;
    while (total < MAX_REGISTROS && entrada >> n >> nv >> r >> s >> c >> t >> p) {
        if (n != convertir(nombre)) {
            nombres[total] = n;
            datos[total] = to_string(nv) + " " + to_string(r) + " " + to_string(s) + " " + to_string(c) + " "
                           + to_string(t) + " " + to_string(p);
            total++;
        }
    }
    entrada.close();

    ofstream salida("partidas.txt");
    for (int i = 0; i < total; i++)
        salida << nombres[i] << " " << datos[i] << endl;
    salida.close();
}
