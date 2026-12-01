#include "Arbol.hpp"

Arbol::Arbol()
{
    raiz = nullptr;
    numPacientes = 0;
}

int Arbol::getNumPacientes() { return numPacientes; }

// El primer paciente que se inserta es el nodo ficticio (habitacion 200) y no se cuenta
void Arbol::insertar(Paciente* p)
{
    if(!raiz) {
        raiz = new NodoArbol(p);
        return;
    }
    raiz = insertar(raiz, p);
    numPacientes++;
}
pnodoAbb Arbol::insertar(pnodoAbb nodo, Paciente* p)
{
    if(!nodo)
        return new NodoArbol(p);
    if(p->get_habitacion() < nodo->dato->get_habitacion())
        nodo->izq = insertar(nodo->izq, p);
    else
        nodo->der = insertar(nodo->der, p);
    return nodo;
}

// Inorden (sustituye a pintar)
void Arbol::inorden(pnodoAbb nodo)
{
    if(!nodo)
        return;
    inorden(nodo->izq);
    nodo->dato->mostrar();
    inorden(nodo->der);
}
void Arbol::mostrarApendicitis()
{
    if(raiz)
        inorden(raiz->izq);
}
void Arbol::mostrarHernias()
{
    if(raiz)
        inorden(raiz->der);
}
void Arbol::mostrarInorden()
{
    if(raiz) {
        inorden(raiz->izq);
        inorden(raiz->der);
    }
}

// Menor y mayor habitacion de cada subarbol (apendicitis = izquierdo, hernias = derecho)
Paciente* Arbol::menor(bool hernia)
{
    if(!raiz)
        return nullptr;
    pnodoAbb nodo;
    if(hernia)
        nodo = raiz->der;
    else
        nodo = raiz->izq;
    if(!nodo)
        return nullptr;
    while(nodo->izq)
        nodo = nodo->izq;
    return nodo->dato;
}
Paciente* Arbol::mayor(bool hernia)
{
    if(!raiz)
        return nullptr;
    pnodoAbb nodo;
    if(hernia)
        nodo = raiz->der;
    else
        nodo = raiz->izq;
    if(!nodo)
        return nullptr;
    while(nodo->der)
        nodo = nodo->der;
    return nodo->dato;
}

// Habitaciones impares (sin contar el ficticio, que es la 200)
int Arbol::contarImpares()
{
    if(!raiz)
        return 0;
    return contarImpares(raiz);
}
int Arbol::contarImpares(pnodoAbb nodo)
{
    if(!nodo)
        return 0;
    int cuenta = 0;
    if(nodo->dato->get_habitacion() % 2 != 0)
        cuenta = 1;
    return cuenta + contarImpares(nodo->izq) + contarImpares(nodo->der);
}

// Nodos hoja (el ficticio no se muestra)
void Arbol::mostrarHojas()
{
    if(raiz) {
        hojas(raiz->izq);
        hojas(raiz->der);
    }
}
void Arbol::hojas(pnodoAbb nodo)
{
    if(!nodo)
        return;
    if(!nodo->izq && !nodo->der)
        nodo->dato->mostrar();
    hojas(nodo->izq);
    hojas(nodo->der);
}

// Eliminar por habitacion. Con dos hijos se sustituye por el predecesor
// (el mayor del subarbol izquierdo). Devuelve el paciente o nullptr si no existe.
Paciente* Arbol::eliminar(int habitacion)
{
    if(!raiz || habitacion == raiz->dato->get_habitacion())
        return nullptr; // el ficticio no se elimina
    Paciente* borrado = nullptr;
    raiz = eliminar(raiz, habitacion, borrado);
    if(borrado)
        numPacientes--;
    return borrado;
}
pnodoAbb Arbol::eliminar(pnodoAbb nodo, int habitacion, Paciente*& borrado)
{
    if(!nodo)
        return nullptr;
    if(habitacion < nodo->dato->get_habitacion())
        nodo->izq = eliminar(nodo->izq, habitacion, borrado);
    else if(habitacion > nodo->dato->get_habitacion())
        nodo->der = eliminar(nodo->der, habitacion, borrado);
    else {
        borrado = nodo->dato;
        if(!nodo->izq) {
            pnodoAbb hijo = nodo->der;
            delete nodo;
            return hijo;
        }
        if(!nodo->der) {
            pnodoAbb hijo = nodo->izq;
            delete nodo;
            return hijo;
        }
        pnodoAbb pred = nodo->izq;
        while(pred->der)
            pred = pred->der;
        Paciente* guardado = borrado; // el paciente a devolver es el que se elimina, no el predecesor
        nodo->dato = pred->dato;
        Paciente* aux = nullptr;
        nodo->izq = eliminar(nodo->izq, pred->dato->get_habitacion(), aux);
        borrado = guardado;
    }
    return nodo;
}

// Para reiniciar: recoge los pacientes (sin el ficticio) y vacia el arbol
void Arbol::recoger(vector<Paciente*>& v)
{
    if(raiz) {
        recoger(raiz->izq, v);
        recoger(raiz->der, v);
    }
}
void Arbol::recoger(pnodoAbb nodo, vector<Paciente*>& v)
{
    if(!nodo)
        return;
    recoger(nodo->izq, v);
    v.push_back(nodo->dato);
    recoger(nodo->der, v);
}
void Arbol::vaciar()
{
    borrarNodos(raiz);
    raiz = nullptr;
    numPacientes = 0;
}
void Arbol::borrarNodos(pnodoAbb nodo)
{
    if(!nodo)
        return;
    borrarNodos(nodo->izq);
    borrarNodos(nodo->der);
    delete nodo;
}

// ---------- Codigo del profesor (solo cambian las dos lineas marcadas) ----------
int Arbol::altura(pnodoAbb nodo)
{
    if(!nodo)
        return 0;
    return 1 + max(altura(nodo->izq), altura(nodo->der));
}

void Arbol::dibujarNodo(vector<string>& output, vector<string>& linkAbove, pnodoAbb nodo, int nivel, int p,
                        char linkChar)
{
    if(!nodo)
        return;

    int h = output.size();
    string SP = " ";

    if(p < 0) {
        string extra(-p, ' ');
        for(string& s : output)
            if(!s.empty())
                s = extra + s;
        for(string& s : linkAbove)
            if(!s.empty())
                s = extra + s;
    }
    if(nivel < h - 1)
        p = max(p, (int)output[nivel + 1].size());
    if(nivel > 0)
        p = max(p, (int)output[nivel - 1].size());
    p = max(p, (int)output[nivel].size());

    if(nodo->izq) {
        int numeroQueQuieroImprimirEnElArbol = nodo->izq->dato->get_habitacion(); // CAMBIADO
        string izqdato = SP + to_string(numeroQueQuieroImprimirEnElArbol) + SP;
        dibujarNodo(output, linkAbove, nodo->izq, nivel + 1, p - izqdato.size(), 'L');
        p = max(p, (int)output[nivel + 1].size());
    }

    int space = p - output[nivel].size();
    if(space > 0)
        output[nivel] += string(space, ' ');
    int numeroQueQuieroImprimirEnElArbol = nodo->dato->get_habitacion(); // CAMBIADO
    string nododato = SP + to_string(numeroQueQuieroImprimirEnElArbol) + SP;
    output[nivel] += nododato;

    space = p + SP.size() - linkAbove[nivel].size();
    if(space > 0)
        linkAbove[nivel] += string(space, ' ');
    linkAbove[nivel] += linkChar;

    if(nodo->der)
        dibujarNodo(output, linkAbove, nodo->der, nivel + 1, output[nivel].size(), 'R');
}
void Arbol::dibujar()
{
    if(!raiz) // AÑADIDO: arbol vacio
        return;
    int h = altura(raiz);
    vector<string> output(h), linkAbove(h);
    dibujarNodo(output, linkAbove, raiz, 0, 5, ' ');

    for(int i = 1; i < h; i++) {
        for(int j = 0; j < linkAbove[i].size(); j++) {
            if(linkAbove[i][j] != ' ') {
                int size = output[i - 1].size();
                if(size < j + 1)
                    output[i - 1] += string(j + 1 - size, ' ');
                int jj = j;
                if(linkAbove[i][j] == 'L') {
                    while(output[i - 1][jj] == ' ')
                        jj++;
                    for(int k = j + 1; k < jj - 1; k++)
                        output[i - 1][k] = '_';
                } else if(linkAbove[i][j] == 'R') {
                    while(output[i - 1][jj] == ' ')
                        jj--;
                    for(int k = j - 1; k > jj + 1; k--)
                        output[i - 1][k] = '_';
                }
                linkAbove[i][j] = '|';
            }
        }
    }

    cout << '\n' << '\n';
    for(int i = 0; i < h; i++) {
        if(i)
            cout << linkAbove[i] << '\n';
        cout << output[i] << '\n';
    }
    cout << '\n' << '\n';
}

Arbol::~Arbol() { vaciar(); }
