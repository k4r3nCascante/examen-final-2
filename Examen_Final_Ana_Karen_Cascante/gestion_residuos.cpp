
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <windows.h>
#include <conio.h>
using namespace std;

// Conversión entero a string
string intToString(int numero){
    char b[50];
    sprintf(b, "%d", numero);
    return string(b);
}

// gotoxy
void gotoxy(int x, int y){
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Ancho consola
int obtenerAnchoConsola(){
    CONSOLE_SCREEN_BUFFER_INFO cs;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cs);
    return cs.srWindow.Right - cs.srWindow.Left + 1;
}

// Texto centrado en una fila
void imprimirCentrado(string texto, int fila){
    int ancho = obtenerAnchoConsola();
    int col = (ancho - texto.length()) / 2;
    if(col < 0) col = 0;
    gotoxy(col, fila);
    cout << texto;
}

// Estructuras
struct Caracteristica{
    string nombre;
    string valor;
};

struct Elemento{
    int id;
    string nombre;
    string descripcion;
    vector<Caracteristica> car;
};

// Mostrar elemento
void mostrarElemento(Elemento e){
    cout << "\n-----------------------------\n";
    cout << "ID: " << e.id << endl;
    cout << "Nombre: " << e.nombre << endl;
    cout << "Descripcion: " << e.descripcion << endl;

    for(int i = 0; i < (int)e.car.size(); i++){
        cout << "- " << e.car[i].nombre << ": " << e.car[i].valor << endl;
    }
}

// Buscar por ID
int buscarPorId(vector<Elemento>& lista, int id){
    for(int i = 0; i < (int)lista.size(); i++){
        if(lista[i].id == id) return i;
    }
    return -1;
}

int main(){

    system("color D0"); // color lila

    // -------------------------------------------------------
    // CRONOGRAMA AUTOMÁTICO 8x11
    // -------------------------------------------------------
    int cronograma[8][11];

    // Fila 1: Limpieza (1 0 1 0 ...)
    for(int j = 0; j < 11; j++)
        cronograma[0][j] = (j % 2 == 0 ? 1 : 0);

    // Fila 2: Recolección (0 1 0 1 ...)
    for(int j = 0; j < 11; j++)
        cronograma[1][j] = (j % 2 == 0 ? 0 : 1);

    // Fila 3: Clasificación (1 1 0 0 ...)
    for(int j = 0; j < 11; j++)
        cronograma[2][j] = (((j / 2) % 2) == 0 ? 1 : 0);

    // Fila 4: Traslado (cada 3)
    for(int j = 0; j < 11; j++)
        cronograma[3][j] = (j % 3 == 0 ? 1 : 0);

    // Fila 5: Revisión (cada 3 empezando en 1)
    for(int j = 0; j < 11; j++)
        cronograma[4][j] = ((j + 1) % 3 == 0 ? 1 : 0);

    // Fila 6: Separación en origen (dos activaciones, dos no)
    for(int j = 0; j < 11; j++)
        cronograma[5][j] = (j % 4 < 2 ? 1 : 0);

    // Fila 7: Pesaje (días clave)
    for(int j = 0; j < 11; j++)
        cronograma[6][j] = (j == 0 || j == 5 || j == 10 ? 1 : 0);

    // Fila 8: Supervisión (cada 5)
    for(int j = 0; j < 11; j++)
        cronograma[7][j] = (j % 5 == 0 ? 1 : 0);

    // -------------------------------------------------------
    vector<Elemento> elementos;
    int siguienteID = 1;
    int opcion;

    do{
        system("cls");

        // Menú principal centrado
        imprimirCentrado("===== SISTEMA DE RESIDUOS =====", 5);
        imprimirCentrado("1. Agregar nuevo elemento", 7);
        imprimirCentrado("2. Editar caracteristicas", 8);
        imprimirCentrado("3. Mostrar todos los elementos", 9);
        imprimirCentrado("4. Buscar por caracteristica", 10);
        imprimirCentrado("5. Buscar por ID", 11);
        imprimirCentrado("6. Agrupar por caracteristica", 12);
        imprimirCentrado("7. Simular traslado", 13);
        imprimirCentrado("8. Ver cronograma", 14);
        imprimirCentrado("0. Salir", 15);

        imprimirCentrado("Opcion: ", 17);
        gotoxy((obtenerAnchoConsola()/2) + 8, 17);
        cin >> opcion;

        // -------------------------------------------------------
        // 1. Agregar nuevo elemento
        // -------------------------------------------------------
        if(opcion == 1){
            Elemento e;
            e.id = siguienteID;

            cin.ignore();
            cout << "\nNombre: ";
            getline(cin, e.nombre);
            cout << "Descripcion: ";
            getline(cin, e.descripcion);

            int cant;
            cout << "Cuantas caracteristicas desea agregar?: ";
            cin >> cant;
            cin.ignore();

            for(int i = 0; i < cant; i++){
                Caracteristica c;
                cout << "Nombre caracteristica: ";
                getline(cin, c.nombre);
                cout << "Valor: ";
                getline(cin, c.valor);
                e.car.push_back(c);
            }

            elementos.push_back(e);
            siguienteID++;

            system("pause");
        }

        // -------------------------------------------------------
        // 2. Editar característica
        // -------------------------------------------------------
        else if(opcion == 2){
            int id;
            cout << "\nID del elemento: ";
            cin >> id;

            int pos = buscarPorId(elementos, id);
            if(pos == -1){
                cout << "No existe.\n";
            } else {
                cin.ignore();
                Caracteristica c;
                cout << "Caracteristica: ";
                getline(cin, c.nombre);
                cout << "Valor: ";
                getline(cin, c.valor);

                bool existe = false;

                for(int i = 0; i < (int)elementos[pos].car.size(); i++){
                    if(elementos[pos].car[i].nombre == c.nombre){
                        elementos[pos].car[i].valor = c.valor;
                        existe = true;
                    }
                }

                if(!existe){
                    elementos[pos].car.push_back(c);
                }
            }
            system("pause");
        }

        // -------------------------------------------------------
        // 3. Mostrar todos
        // -------------------------------------------------------
        else if(opcion == 3){
            for(int i = 0; i < (int)elementos.size(); i++){
                mostrarElemento(elementos[i]);
            }
            system("pause");
        }

        // -------------------------------------------------------
        // 4. Buscar por característica
        // -------------------------------------------------------
        else if(opcion == 4){

            cin.ignore();
            string nom, val;

            cout << "\nNombre de la caracteristica: ";
            getline(cin, nom);
            cout << "Valor: ";
            getline(cin, val);

            for(int i = 0; i < (int)elementos.size(); i++){
                Elemento e = elementos[i];
                for(int j = 0; j < (int)e.car.size(); j++){
                    if(e.car[j].nombre == nom && e.car[j].valor == val){
                        mostrarElemento(e);
                    }
                }
            }
            system("pause");
        }

        // -------------------------------------------------------
        // 5. Buscar por ID
        // -------------------------------------------------------
        else if(opcion == 5){
            int id;
            cout << "\nID: ";
            cin >> id;

            int pos = buscarPorId(elementos, id);

            if(pos == -1){
                cout << "No existe.\n";
            } else {
                mostrarElemento(elementos[pos]);
            }

            system("pause");
        }

        // -------------------------------------------------------
        // 6. Agrupar por característica
        // -------------------------------------------------------
        else if(opcion == 6){

            cin.ignore();
            string nom, val;

            cout << "\nCaracteristica: ";
            getline(cin, nom);
            cout << "Valor: ";
            getline(cin, val);

            for(int i = 0; i < (int)elementos.size(); i++){
                Elemento e = elementos[i];
                for(int j = 0; j < (int)e.car.size(); j++){
                    if(e.car[j].nombre == nom && e.car[j].valor == val){
                        mostrarElemento(e);
                    }
                }
            }

            system("pause");
        }

        // -------------------------------------------------------
        // 7. Simular traslado
        // -------------------------------------------------------
        else if(opcion == 7){

            int o, d, cant;

            cout << "\nID origen: ";
            cin >> o;
            cout << "ID destino: ";
            cin >> d;
            cout << "Cantidad (Kg): ";
            cin >> cant;

            int po = buscarPorId(elementos, o);
            int pd = buscarPorId(elementos, d);

            if(po == -1 || pd == -1){
                cout << "IDs invalidos.\n";
            } else {

                int co = 0, cd = 0;

                for(int i = 0; i < (int)elementos[po].car.size(); i++){
                    if(elementos[po].car[i].nombre == "cantidadKg")
                        co = atoi(elementos[po].car[i].valor.c_str());
                }

                for(int i = 0; i < (int)elementos[pd].car.size(); i++){
                    if(elementos[pd].car[i].nombre == "cantidadKg")
                        cd = atoi(elementos[pd].car[i].valor.c_str());
                }

                if(cant > co) cant = co;

                co -= cant;
                cd += cant;

                bool eo = false;
                for(int i = 0; i < (int)elementos[po].car.size(); i++){
                    if(elementos[po].car[i].nombre == "cantidadKg"){
                        elementos[po].car[i].valor = intToString(co);
                        eo = true;
                    }
                }
                if(!eo){
                    Caracteristica k;
                    k.nombre = "cantidadKg";
                    k.valor = intToString(co);
                    elementos[po].car.push_back(k);
                }

                bool ed = false;
                for(int i = 0; i < (int)elementos[pd].car.size(); i++){
                    if(elementos[pd].car[i].nombre == "cantidadKg"){
                        elementos[pd].car[i].valor = intToString(cd);
                        ed = true;
                    }
                }
                if(!ed){
                    Caracteristica k;
                    k.nombre = "cantidadKg";
                    k.valor = intToString(cd);
                    elementos[pd].car.push_back(k);
                }
            }

            system("pause");
        }

        // -------------------------------------------------------
        // 8. Ver cronograma
        // -------------------------------------------------------
        else if(opcion == 8){

            string actividades[8] = {
                "Limpieza",
                "Recoleccion",
                "Clasificacion",
                "Traslado",
                "Revision",
                "Separacion",
                "Pesaje",
                "Supervision"
            };

            cout << "\nCRONOGRAMA 8x11\n\n";
            for(int i = 0; i < 8; i++){
                cout << actividades[i] << "\t";
                for(int j = 0; j < 11; j++){
                    cout << cronograma[i][j] << " ";
                }
                cout << endl;
            }

            system("pause");
        }

    }while(opcion != 0);

    return 0;
}

