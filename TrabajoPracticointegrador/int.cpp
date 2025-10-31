#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ================= PROTOTIPOS =================
int DesplegarMenu();
void Jugar(string jugador1, string jugador2);
void Creditos();
void Estadisticas();
bool ValidarDadosRepetidos(int dados[3]);
bool VerificarEscalera(int dados[3]);
int valorLlave(int dado);
int valorGema(int dado);
bool puedeAbrirCofre(int ronda, int dados[]);


int main() {
    srand(time(NULL)); 
    int opcion;
    string jugador1, jugador2;

    do {
        opcion = DesplegarMenu();
        switch(opcion) {
            case 1:
                system("cls");
                cout << "Ingrese nombre del Jugador 1: ";
                cin >> jugador1;
                cout << "Ingrese nombre del Jugador 2: ";
                cin >> jugador2;
                Jugar(jugador1, jugador2);
                break;
            case 2:
                Estadisticas();
                break;
            case 3:
                Creditos();
                break;
            case 0:
                cout << "Saliendo del juego..." << endl;
                break;
        }
    } while(opcion != 0);

    return 0;
}

int DesplegarMenu() {
    int opcion;
    do {
        system("cls");
        system("color 0B");
        cout << "===== MENU PRINCIPAL =====" << endl;
        cout << "1 - Jugar" << endl;
        cout << "2 - Estadisticas" << endl;
        cout << "3 - Creditos" << endl;
        cout << "0 - Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
    } while(opcion < 0 || opcion > 3);

    return opcion;
}

// FASE DE JUEGO 
void Jugar(string jugador1, string jugador2) {
    int monedaJugador1 = 150, monedaJugador2 = 150;
    int dadoJugador1[4], dadoJugador2[4];

    // ======= FASE INICIAL =======
    for(int competencia = 1; competencia <=3; competencia++) {
        system("cls");
        cout << "FASE INICIAL - COMPETENCIA #" << competencia << endl;

        if(competencia == 1) {
            dadoJugador1[0] = (rand() % 6) + 1;
            dadoJugador2[0] = (rand() % 6) + 1;

            cout << jugador1 << " tira: [" << dadoJugador1[0] << "]" << endl;
            cout << jugador2 << " tira: [" << dadoJugador2[0] << "]" << endl;

            if(dadoJugador1[0] > dadoJugador2[0]) {
                monedaJugador1 += 50;
                cout << jugador1 << " gana 50 monedas." << endl;
            } else if(dadoJugador2[0] > dadoJugador1[0]) {
                monedaJugador2 += 50;
                cout << jugador2 << " gana 50 monedas." << endl;
            } else {
                monedaJugador1 += 25;
                monedaJugador2 += 25;
                cout << "Empate, ambos ganan 25 monedas." << endl;
            }
        }

        if(competencia == 2) {
            for(int i=0; i<3; i++) {
                dadoJugador1[i] = (rand() % 6) + 1;
                dadoJugador2[i] = (rand() % 6) + 1;
            }

            cout << jugador1 << " tira: [" << dadoJugador1[0] << ", " << dadoJugador1[1] << ", " << dadoJugador1[2] << "]" << endl;
            cout << jugador2 << " tira: [" << dadoJugador2[0] << ", " << dadoJugador2[1] << ", " << dadoJugador2[2] << "]" << endl;

            bool rep1 = ValidarDadosRepetidos(dadoJugador1);
            bool rep2 = ValidarDadosRepetidos(dadoJugador2);

            if(!rep1 && !rep2) {
                monedaJugador1 += 25;
                monedaJugador2 += 25;
                cout << "Ambos tienen dados distintos. Ganan 25 monedas cada uno." << endl;
            } else if(!rep1) {
                monedaJugador1 += 50;
                cout << jugador1 << " gana 50 monedas." << endl;
            } else if(!rep2) {
                monedaJugador2 += 50;
                cout << jugador2 << " gana 50 monedas." << endl;
            } else {
                cout << "Ninguno gana." << endl;
            }
        }

        if(competencia == 3) {
            for(int i=0; i<3; i++) {
                dadoJugador1[i] = (rand() % 6) + 1;
                dadoJugador2[i] = (rand() % 6) + 1;
            }

            cout << jugador1 << " tira: [" << dadoJugador1[0] << ", " << dadoJugador1[1] << ", " << dadoJugador1[2] << "]" << endl;
            cout << jugador2 << " tira: [" << dadoJugador2[0] << ", " << dadoJugador2[1] << ", " << dadoJugador2[2] << "]" << endl;

            bool esc1 = VerificarEscalera(dadoJugador1);
            bool esc2 = VerificarEscalera(dadoJugador2);

            if(esc1 && esc2) {
                monedaJugador1 += 25;
                monedaJugador2 += 25;
                cout << "Ambos obtuvieron escalera. Ganan 25 monedas." << endl;
            } else if(esc1) {
                monedaJugador1 += 50;
                cout << jugador1 << " obtiene escalera y gana 50 monedas." << endl;
            } else if(esc2) {
                monedaJugador2 += 50;
                cout << jugador2 << " obtiene escalera y gana 50 monedas." << endl;
            } else {
                cout << "Ninguno obtuvo escalera." << endl;
            }
        }

        cout << "\nMonedas: " << jugador1 << "=" << monedaJugador1 << " | " << jugador2 << "=" << monedaJugador2 << endl;
        system("pause");
    }

  
    for(int ronda = 1; ronda <= 3; ronda++) {
        system("cls");
        cout << "FASE DE BUSQUEDA | RONDA " << ronda << endl;
        cout << "==============================" << endl;

        for(int jugador = 1; jugador <= 2; jugador++) {
            string nombre = (jugador == 1) ? jugador1 : jugador2;
            int &monedas = (jugador == 1) ? monedaJugador1 : monedaJugador2;

            int dados[5];
            for(int i=0; i<5; i++) {
                dados[i] = (rand() % 6) + 1;
            }

            cout << "\nTurno de " << nombre << " | Cofre: ";
            if(ronda==1) cout << "Madera";
            if(ronda==2) cout << "Piedra";
            if(ronda==3) cout << "Metal";
            cout << "\nTirada: [ ";
            for(int i=0; i<5; i++) cout << dados[i] << " ";
            cout << "]" << endl;

            bool abrir = puedeAbrirCofre(ronda, dados);
            int ganancia = 0;

            if(abrir) {
                cout << "Puede abrir el cofre." << endl;
                for(int i=0; i<5; i++) {
                    if(dados[i] >= 4 && dados[i] <= 6) ganancia += valorGema(dados[i]);
                    if(dados[i] >= 1 && dados[i] <= 3) ganancia += valorLlave(dados[i]);
                }
                monedas += ganancia;
                cout << "Ganancia total de la ronda: +" << ganancia << " monedas." << endl;
            } else {
                cout << "No puede abrir el cofre. Vende todas sus llaves." << endl;
                for(int i=0; i<5; i++) {
                    if(dados[i] >= 1 && dados[i] <= 3) ganancia += valorLlave(dados[i]);
                }
                monedas += ganancia;
                cout << "Gana por venta de llaves: +" << ganancia << " monedas." << endl;
            }

            cout << "Monedas actuales de " << nombre << ": " << monedas << endl;
            system("pause");
        }
    }

    cout << "\n=== FIN DE LAS FASES ===" << endl;
    cout << jugador1 << ": " << monedaJugador1 << " monedas | "
         << jugador2 << ": " << monedaJugador2 << " monedas" << endl;
    system("pause");
}


bool ValidarDadosRepetidos(int dados[3]) {
    return (dados[0]==dados[1] || dados[0]==dados[2] || dados[1]==dados[2]);
}

bool VerificarEscalera(int dados[3]) {
   
    for(int i=0;i<3;i++){
        for(int j=i+1;j<3;j++){
            if(dados[j] < dados[i]){
                int aux = dados[i];
                dados[i] = dados[j];
                dados[j] = aux;
            }
        }
    }


    int escaleras[4][3] = {
        {1,2,3}, {4,5,6}, {2,4,6}, {1,3,5}
    };

    for(int e=0;e<4;e++){
        if(dados[0]==escaleras[e][0] && dados[1]==escaleras[e][1] && dados[2]==escaleras[e][2])
            return true;
    }
    return false;
}

int valorLlave(int dado) {
    if(dado == 1) return 10;
    if(dado == 2) return 20;
    if(dado == 3) return 30;
    return 0;
}

int valorGema(int dado) {
    if(dado == 4) return 40;
    if(dado == 5) return 50;
    if(dado == 6) return 60;
    return 0;
}

bool puedeAbrirCofre(int ronda, int dados[]) {
    for(int i=0; i<5; i++) {
        if(dados[i] == ronda) return true;
    }
    return false;
}

// ================= OTRAS OPCIONES =================
void Creditos() {
    system("cls");
    system("color 0A");
    cout << "=========== CREDITOS ===========" << endl;
    cout << "Desarrollador: Ignacio Barcos" << endl;
    cout << "Materia: Programacion I" << endl;
    cout << "Proyecto: Roll and Return" << endl;
    cout << "==============================" << endl;
    system("pause");
}

void Estadisticas() {
    system("cls");
    cout << "Modulo de estadisticas en construccion..." << endl;
    system("pause");
}


