#pragma once
#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

struct Termino
{
    int coeficiente;
    int exponente;
    Termino *siguiente;
};

Termino *crearNodo(int coef, int exp)
{
    Termino *nuevo = new Termino;
    nuevo->coeficiente = coef;
    nuevo->exponente = exp;
    nuevo->siguiente = nullptr;
    return nuevo;
}

Termino *insertarTermino(Termino *cabeza, int coef, int exp)
{
    if (coef == 0)
        return cabeza;

    if (cabeza == nullptr || exp > cabeza->exponente)
    {
        Termino *nuevo = crearNodo(coef, exp);
        nuevo->siguiente = cabeza;
        return nuevo;
    }

    if (cabeza->exponente == exp)
    {
        cabeza->coeficiente = cabeza->coeficiente + coef;
        if (cabeza->coeficiente == 0)
        {
            Termino *temp = cabeza->siguiente;
            delete cabeza;
            return temp;
        }
        return cabeza;
    }

    Termino *actual = cabeza;
    while (actual->siguiente != nullptr && actual->siguiente->exponente > exp)
        actual = actual->siguiente;

    if (actual->siguiente != nullptr && actual->siguiente->exponente == exp)
    {
        actual->siguiente->coeficiente = actual->siguiente->coeficiente + coef;
        if (actual->siguiente->coeficiente == 0)
        {
            Termino *temp = actual->siguiente->siguiente;
            delete actual->siguiente;
            actual->siguiente = temp;
        }
    }
    else
    {
        Termino *nuevo = crearNodo(coef, exp);
        nuevo->siguiente = actual->siguiente;
        actual->siguiente = nuevo;
    }
    return cabeza;
}

void imprimirPolinomio(Termino *cabeza)
{
    if (cabeza == nullptr)
    {
        cout << "0" << endl;
        return;
    }

    Termino *actual = cabeza;
    bool primero = true;
    while (actual != nullptr)
    {
        int coef = actual->coeficiente;
        int exp = actual->exponente;

        if (primero)
        {
            if (coef < 0)
                cout << "-";
            primero = false;
        }
        else
        {
            if (coef < 0)
                cout << " - ";
            else
                cout << " + ";
        }

        int absCoef = abs(coef);
        if (exp == 0 || absCoef != 1)
            cout << absCoef;
        if (exp == 1)
            cout << "x";
        else if (exp > 1)
            cout << "x^" << exp;

        actual = actual->siguiente;
    }
    cout << endl;
}

void pintarPolinomio(string nombre, Termino *cabeza)
{
    cout << nombre << " = ";
    imprimirPolinomio(cabeza);
    cout << endl;

    if (cabeza == nullptr)
    {
        cout << "punta -> \\" << endl;
        return;
    }

    int k = 0;
    cout << "punta -> ";
    for (Termino *p = cabeza; p != nullptr; p = p->siguiente)
    {
        cout << "[ " << p->coeficiente << " | " << p->exponente << " | ";
        if (p->siguiente != nullptr)
            cout << "*";
        else
            cout << "\\";
        cout << " ]";

        if (p->siguiente != nullptr)
        {
            cout << "--->";
            if ((k + 1) % 4 == 0)
                cout << endl << "          ";
        }
        k++;
    }
    cout << endl << endl;
    cout << "(cada nodo: [ coef | exp | liga ],  \\ = null)" << endl;
}

int destruirPolinomio(Termino *&cabeza)
{
    int contador = 0;
    while (cabeza != nullptr)
    {
        Termino *temp = cabeza;
        cabeza = cabeza->siguiente;
        delete temp;
        contador++;
    }
    return contador;
}

Termino *sumarPolinomios(Termino *p1, Termino *p2)
{
    Termino *resultado = nullptr;

    Termino *actual = p1;
    while (actual != nullptr)
    {
        resultado = insertarTermino(resultado, actual->coeficiente, actual->exponente);
        actual = actual->siguiente;
    }

    actual = p2;
    while (actual != nullptr)
    {
        resultado = insertarTermino(resultado, actual->coeficiente, actual->exponente);
        actual = actual->siguiente;
    }
    return resultado;
}

Termino *multiplicarPolinomios(Termino *p1, Termino *p2)
{
    Termino *resultado = nullptr;
    Termino *t1 = p1;

    while (t1 != nullptr)
    {
        Termino *t2 = p2;
        while (t2 != nullptr)
        {
            int nuevoCoef = t1->coeficiente * t2->coeficiente;
            int nuevoExp = t1->exponente + t2->exponente;
            resultado = insertarTermino(resultado, nuevoCoef, nuevoExp);
            t2 = t2->siguiente;
        }
        t1 = t1->siguiente;
    }
    return resultado;
}

float evaluarPolinomio(Termino *cabeza, float x)
{
    float resultado = 0;
    Termino *actual = cabeza;
    while (actual != nullptr)
    {
        resultado = resultado + actual->coeficiente * pow(x, actual->exponente);
        actual = actual->siguiente;
    }
    return resultado;
}

Termino *derivarPolinomio(Termino *cabeza)
{
    Termino *resultado = nullptr;
    Termino *actual = cabeza;
    while (actual != nullptr)
    {
        if (actual->exponente != 0)
        {
            int nuevoCoef = actual->coeficiente * actual->exponente;
            int nuevoExp = actual->exponente - 1;
            resultado = insertarTermino(resultado, nuevoCoef, nuevoExp);
        }
        actual = actual->siguiente;
    }
    return resultado;
}

int contarTerminos(Termino *cabeza)
{
    int contador = 0;
    Termino *actual = cabeza;
    while (actual != nullptr)
    {
        contador++;
        actual = actual->siguiente;
    }
    return contador;
}

int gradoPolinomio(Termino *cabeza)
{
    if (cabeza == nullptr)
        return -1;
    return cabeza->exponente;
}

void separador(string titulo)
{
    cout << "\n" << string(55, '=') << endl;
    cout << "  " << titulo << endl;
    cout << string(55, '=') << endl;
}

#include "PolF1.cpp"
#include "PolF2.cpp"

bool sonIguales(Termino *a, const PolF2 &b)
{
    Termino *actual = a;
    int i = 1;

    while (actual != nullptr && i < b.vec[0] * 2 + 1)
    {
        if (actual->exponente != b.vec[i] || actual->coeficiente != b.vec[i + 1])
            return false;
        actual = actual->siguiente;
        i = i + 2;
    }
    return actual == nullptr && i >= b.vec[0] * 2 + 1;
}

PolF2 copia(Termino *a)
{
    PolF2 resultado = crearPolF2("Copia");
    for (Termino *actual = a; actual != nullptr; actual = actual->siguiente)
        insertarTermino(resultado, actual->coeficiente, actual->exponente);
    return resultado;
}

// POLF3 no, él sí estuvo relajado
