#ifndef NODOARBOL_HPP
#define NODOARBOL_HPP
#include <iostream>
#include "Paciente.hpp"
class NodoArbol
{
public:
    NodoArbol(int dato);
    ~NodoArbol();

private:
    Paciente* dato; //datos de paciente
    NodoArbol* izq;
    NodoArbol* der;

    friend class Arbol;
};
typedef NodoArbol* pnodoAbb;
#endif // NODOARBOL_HPP
