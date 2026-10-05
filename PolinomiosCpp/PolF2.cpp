#ifndef POLF2_CPP
#define POLF2_CPP
#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;

struct PolF2
{
    string nombre;
    int n;
    int *vec;
};

PolF2 crearPolF2(string nombre)
{
    PolF2 p;
    p.nombre = nombre;
    p.n = 1;
    p.vec = new int[1];
    p.vec[0] = 0;
    return p;
}

bool redimensionar(PolF2 &p, int x)
{
    if (x == 0)
        return false;
    if (x < 0 && p.n + x < p.vec[0] * 2 + 1)
        return false;

    int nuevoN = p.n + x;
    int *aux = new int[nuevoN];
    for (int i = 0; i < nuevoN; i++)
        aux[i] = 0;

    int copiar = p.n;
    if (nuevoN < copiar)
        copiar = nuevoN;
    for (int i = 0; i < copiar; i++)
        aux[i] = p.vec[i];

    delete[] p.vec;
    p.vec = aux;
    p.n = nuevoN;
    return true;
}

void insertarTermino(PolF2 &p, int coef, int exp)
{
    if (coef == 0)
        return;

    int i = 1;
    while (i < p.vec[0] * 2 + 1 && p.vec[i] > exp)
        i = i + 2;

    if (i < p.vec[0] * 2 + 1 && p.vec[i] == exp)
    {
        int suma = p.vec[i + 1] + coef;
        if (suma != 0)
        {
            p.vec[i + 1] = suma;
        }
        else
        {
            for (int j = i + 2; j < p.vec[0] * 2 + 1; j++)
                p.vec[j - 2] = p.vec[j];
            p.vec[0] = p.vec[0] - 1;
            redimensionar(p, -2);
        }
    }
    else
    {
        redimensionar(p, 2);
        for (int j = p.vec[0] * 2; j >= i; j--)
            p.vec[j + 2] = p.vec[j];
        p.vec[i] = exp;
        p.vec[i + 1] = coef;
        p.vec[0] = p.vec[0] + 1;
    }
}

void imprimirPolinomio(const PolF2 &p)
{
    if (p.vec[0] == 0)
    {
        cout << "0" << endl;
        return;
    }
    bool primero = true;
    for (int i = 1; i < p.vec[0] * 2 + 1; i = i + 2)
    {
        int exp = p.vec[i];
        int coef = p.vec[i + 1];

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
    }
    cout << endl;
}

void pintarPolinomio(const PolF2 &p)
{
    cout << p.nombre << " = ";
    imprimirPolinomio(p);
    cout << endl;

    for (int ini = 0; ini < p.n; ini += 10)
    {
        int fin = ini + 10;
        if (fin > p.n)
            fin = p.n;

        cout << left << setw(7) << "pos" << right;
        for (int j = ini; j < fin; j++)
            cout << setw(7) << (j + 1);
        cout << endl;

        cout << string(7, ' ');
        for (int j = ini; j < fin; j++)
            cout << "+------";
        cout << "+" << endl;

        cout << left << setw(7) << "vec" << right;
        for (int j = ini; j < fin; j++)
            cout << "|" << setw(6) << p.vec[j];
        cout << "|" << endl;

        cout << string(7, ' ');
        for (int j = ini; j < fin; j++)
            cout << "+------";
        cout << "+" << endl;

        cout << left << setw(7) << "rol" << right;
        for (int j = ini; j < fin; j++)
        {
            if (j == 0)
                cout << setw(7) << "#term";
            else if (j < p.vec[0] * 2 + 1)
            {
                if (j % 2 == 1)
                    cout << setw(7) << "exp";
                else
                    cout << setw(7) << "coe";
            }
            else
                cout << setw(7) << "";
        }
        cout << endl;
    }
}

int destruirPolinomio(PolF2 &p)
{
    int contador = p.vec[0];
    delete[] p.vec;
    p.vec = nullptr;
    p.n = 0;
    return contador;
}

PolF2 sumarPolinomios(const PolF2 &p1, const PolF2 &p2)
{
    PolF2 resultado = crearPolF2("R");
    for (int i = 1; i < p1.vec[0] * 2 + 1; i = i + 2)
        insertarTermino(resultado, p1.vec[i + 1], p1.vec[i]);
    for (int i = 1; i < p2.vec[0] * 2 + 1; i = i + 2)
        insertarTermino(resultado, p2.vec[i + 1], p2.vec[i]);
    return resultado;
}

PolF2 multiplicarPolinomios(const PolF2 &p1, const PolF2 &p2)
{
    PolF2 resultado = crearPolF2("R");
    for (int i = 1; i < p1.vec[0] * 2 + 1; i = i + 2)
    {
        for (int j = 1; j < p2.vec[0] * 2 + 1; j = j + 2)
        {
            int nuevoCoef = p1.vec[i + 1] * p2.vec[j + 1];
            int nuevoExp = p1.vec[i] + p2.vec[j];
            insertarTermino(resultado, nuevoCoef, nuevoExp);
        }
    }
    return resultado;
}

float evaluarPolinomio(const PolF2 &p, float x)
{
    float resultado = 0;
    for (int i = 1; i < p.vec[0] * 2 + 1; i = i + 2)
        resultado = resultado + p.vec[i + 1] * pow(x, p.vec[i]);
    return resultado;
}

PolF2 derivarPolinomio(const PolF2 &p)
{
    PolF2 resultado = crearPolF2("R");
    for (int i = 1; i < p.vec[0] * 2 + 1; i = i + 2)
    {
        if (p.vec[i] != 0)
            insertarTermino(resultado, p.vec[i + 1] * p.vec[i], p.vec[i] - 1);
    }
    return resultado;
}

int contarTerminos(const PolF2 &p)
{
    return p.vec[0];
}

int gradoPolinomio(const PolF2 &p)
{
    if (p.vec[0] == 0)
        return -1;
    return p.vec[1];
}

#include "PolF1.cpp"
#include "PolF3.cpp"

PolF1 sumar(const PolF2 &a, Termino *b)
{
    PolF1 resultado = crearPolF1("R");

    for (int i = 1; i < a.vec[0] * 2 + 1; i = i + 2)
        insertarTermino(resultado, a.vec[i + 1], a.vec[i]);

    for (Termino *actual = b; actual != nullptr; actual = actual->siguiente)
        insertarTermino(resultado, actual->coeficiente, actual->exponente);

    return resultado;
}

Termino *multiplicar(const PolF2 &a, const PolF1 &b)
{
    Termino *resultado = nullptr;

    for (int i = 1; i < a.vec[0] * 2 + 1; i = i + 2)
    {
        for (int j = 1; j < b.vec[0] + 2; j++)
        {
            int expB = b.vec[0] + 1 - j;
            resultado = insertarTermino(resultado, a.vec[i + 1] * b.vec[j], a.vec[i] + expB);
        }
    }
    return resultado;
}
#endif

/*Profe, si ve comandos que no nos enseñó fue que se los tuve que consultar a Claude porque
habían unos errores que no se me resolvían con nada :((*/